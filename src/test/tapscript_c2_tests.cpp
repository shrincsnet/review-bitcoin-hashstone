// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/shrincs.h>
#include <primitives/transaction.h>
#include <script/interpreter.h>
#include <script/p521.h>
#include <script/script.h>
#include <script/script_error.h>
#include <test/util/setup_common.h>
#include <uint256.h>

#include <boost/test/unit_test.hpp>

#include <cstdint>
#include <span>
#include <utility>
#include <vector>

// Rules of script leaf version 0xc2 (bip-tapscript-c2) and of P2MR outputs (BIP 360) that need no
// real signature: what each script flag turns on, what a check of each key type costs, and what the
// signature checkers do by default and without the spent outputs.

using valtype = std::vector<unsigned char>;

namespace {

constexpr script_verify_flags BASE_FLAGS{SCRIPT_VERIFY_P2SH | SCRIPT_VERIFY_WITNESS | SCRIPT_VERIFY_TAPROOT};
constexpr script_verify_flags FLAGS{BASE_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_TAPSCRIPT_C2};

/** Counts the checks of each key type. A signature is valid if its first byte is odd. */
class CountingChecker : public BaseSignatureChecker
{
    static bool Check(std::span<const unsigned char> sig, ScriptError* serror, ScriptError error)
    {
        if (sig[0] & 1) return true;
        if (serror) *serror = error;
        return false;
    }

public:
    mutable int schnorr{0}, shrincs{0}, p521{0};

    bool CheckSchnorrSignature(std::span<const unsigned char> sig, std::span<const unsigned char>, SigVersion, ScriptExecutionData&, ScriptError* serror) const override
    {
        ++schnorr;
        return Check(sig, serror, SCRIPT_ERR_SCHNORR_SIG);
    }
    bool CheckShrincsSignature(std::span<const unsigned char> sig, std::span<const unsigned char>, SigVersion, ScriptExecutionData&, ScriptError* serror) const override
    {
        ++shrincs;
        return Check(sig, serror, SCRIPT_ERR_SHRINCS_SIG);
    }
    bool CheckP521Signature(std::span<const unsigned char> sig, std::span<const unsigned char>, SigVersion, ScriptExecutionData&, ScriptError* serror) const override
    {
        ++p521;
        return Check(sig, serror, SCRIPT_ERR_P521_SIG);
    }
};

/** The scriptPubKey and witness stack that spend a P2MR output whose only leaf is script. */
std::pair<CScript, std::vector<valtype>> SingleLeaf(std::vector<valtype> stack, const CScript& script, uint8_t leaf_version)
{
    const valtype control{uint8_t(leaf_version | 1)};
    const uint256 root{ComputeP2MRMerkleRoot(control, ComputeTapleafHash(leaf_version, script))};
    stack.emplace_back(script.begin(), script.end());
    stack.push_back(control);
    return {CScript() << OP_2 << ToByteVector(root), std::move(stack)};
}

ScriptError Spend(const std::vector<valtype>& stack, const CScript& script, script_verify_flags flags, const BaseSignatureChecker& checker, uint8_t leaf_version = TAPROOT_LEAF_TAPSCRIPT_C2)
{
    const auto [script_pubkey, witness_stack]{SingleLeaf(stack, script, leaf_version)};
    const CScriptWitness witness{witness_stack};
    ScriptError err;
    const bool ret{VerifyScript(CScript(), script_pubkey, &witness, flags, checker, &err)};
    BOOST_CHECK_EQUAL(ret, err == SCRIPT_ERR_OK);
    return err;
}

/** Run script with a validation weight budget of exactly budget. */
ScriptError Run(const CScript& script, SigVersion sigversion, int64_t budget, const BaseSignatureChecker& checker, script_verify_flags flags = FLAGS)
{
    std::vector<valtype> stack;
    ScriptExecutionData execdata;
    execdata.m_validation_weight_left = budget;
    execdata.m_validation_weight_left_init = true;
    ScriptError err;
    const bool ret{EvalScript(stack, script, flags, checker, sigversion, execdata, &err)};
    BOOST_CHECK_EQUAL(ret, err == SCRIPT_ERR_OK);
    return err;
}

} // namespace

BOOST_FIXTURE_TEST_SUITE(tapscript_c2_tests, BasicTestingSetup)

// SCRIPT_VERIFY_P2MR makes a witness v2 program of 32 bytes a P2MR output, and
// SCRIPT_VERIFY_TAPSCRIPT_C2 gives leaf version 0xc2 its rules. Without its flag each stays what it
// was: valid, and discouraged.
BOOST_AUTO_TEST_CASE(flags)
{
    const BaseSignatureChecker checker;
    const CScript fails{CScript() << OP_0};

    BOOST_CHECK_EQUAL(Spend({}, fails, FLAGS, checker), SCRIPT_ERR_EVAL_FALSE);
    BOOST_CHECK_EQUAL(Spend({}, CScript() << OP_1, FLAGS, checker), SCRIPT_ERR_OK);

    // P2MR without leaf version 0xc2: the leaf is of an unknown version, and leaf version 0xc0 runs.
    const script_verify_flags p2mr_only{BASE_FLAGS | SCRIPT_VERIFY_P2MR};
    BOOST_CHECK_EQUAL(Spend({}, fails, p2mr_only, checker), SCRIPT_ERR_OK);
    BOOST_CHECK_EQUAL(Spend({}, fails, p2mr_only | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_TAPROOT_VERSION, checker), SCRIPT_ERR_DISCOURAGE_UPGRADABLE_TAPROOT_VERSION);
    BOOST_CHECK_EQUAL(Spend({}, fails, p2mr_only, checker, TAPROOT_LEAF_TAPSCRIPT), SCRIPT_ERR_EVAL_FALSE);
    BOOST_CHECK_EQUAL(Spend({}, fails, FLAGS, checker, TAPROOT_LEAF_TAPSCRIPT), SCRIPT_ERR_EVAL_FALSE);
    // The commitment is checked before the leaf version is looked at.
    {
        auto [script_pubkey, witness_stack]{SingleLeaf({}, fails, TAPROOT_LEAF_TAPSCRIPT_C2)};
        witness_stack.back()[0] = TAPROOT_LEAF_TAPSCRIPT | 1;
        const CScriptWitness witness{witness_stack};
        ScriptError err;
        BOOST_CHECK(!VerifyScript(CScript(), script_pubkey, &witness, p2mr_only, checker, &err));
        BOOST_CHECK_EQUAL(err, SCRIPT_ERR_WITNESS_PROGRAM_MISMATCH);
    }

    // Leaf version 0xc2 without P2MR: the output is an unknown witness program.
    const script_verify_flags c2_only{BASE_FLAGS | SCRIPT_VERIFY_TAPSCRIPT_C2};
    BOOST_CHECK_EQUAL(Spend({}, fails, c2_only, checker), SCRIPT_ERR_OK);
    BOOST_CHECK_EQUAL(Spend({}, fails, c2_only | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM, checker), SCRIPT_ERR_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM);
    BOOST_CHECK_EQUAL(Spend({}, fails, FLAGS | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_TAPROOT_VERSION, checker), SCRIPT_ERR_EVAL_FALSE);
}

// A witness v2 program of 32 bytes inside P2SH is not a P2MR output.
BOOST_AUTO_TEST_CASE(p2sh_wrapped)
{
    const BaseSignatureChecker checker;
    const auto [redeem_script, witness_stack]{SingleLeaf({}, CScript() << OP_0, TAPROOT_LEAF_TAPSCRIPT_C2)};
    const CScriptWitness witness{witness_stack};
    const CScript script_pubkey{CScript() << OP_HASH160 << ToByteVector(CScriptID(redeem_script)) << OP_EQUAL};
    const CScript script_sig{CScript() << valtype(redeem_script.begin(), redeem_script.end())};
    ScriptError err;
    BOOST_CHECK(VerifyScript(script_sig, script_pubkey, &witness, FLAGS, checker, &err));
    BOOST_CHECK_EQUAL(err, SCRIPT_ERR_OK);
    BOOST_CHECK(!VerifyScript(script_sig, script_pubkey, &witness, FLAGS | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM, checker, &err));
    BOOST_CHECK_EQUAL(err, SCRIPT_ERR_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM);
}

// The key size selects the check and its charge in leaf version 0xc2 alone. In leaf version 0xc0
// keys of 48 and 66 bytes stay of an unknown type: charged 50, and not checked.
BOOST_AUTO_TEST_CASE(validation_weight)
{
    struct Case {
        size_t key_size;
        unsigned char sig_first;
        int64_t weight;
        int CountingChecker::* counter;
    };
    static const Case C2_CASES[]{
        {32, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, &CountingChecker::schnorr},
        {shrincs::PUBKEY_SIZE, 0x01, VALIDATION_WEIGHT_SHRINCS_STATEFUL, &CountingChecker::shrincs},
        {shrincs::PUBKEY_SIZE, 0xfd, VALIDATION_WEIGHT_SHRINCS_STATEFUL, &CountingChecker::shrincs},
        {shrincs::PUBKEY_SIZE, SHRINCS_STATELESS_INDICATOR, VALIDATION_WEIGHT_SHRINCS_STATELESS, &CountingChecker::shrincs},
        {P521_PUBKEY_SIZE, 0x01, VALIDATION_WEIGHT_P521, &CountingChecker::p521},
        {33, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, nullptr},
        {47, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, nullptr},
        {49, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, nullptr},
        {65, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, nullptr},
        {67, 0x01, VALIDATION_WEIGHT_PER_SIGOP_PASSED, nullptr},
    };
    BOOST_CHECK_EQUAL(VALIDATION_WEIGHT_SHRINCS_STATEFUL, 160);
    BOOST_CHECK_EQUAL(VALIDATION_WEIGHT_SHRINCS_STATELESS, 750);
    BOOST_CHECK_EQUAL(VALIDATION_WEIGHT_P521, 201);

    constexpr int CHECKS{3};
    for (const Case& c : C2_CASES) {
        const valtype sig{c.sig_first, 0x00}, key(c.key_size, 0x02);
        // One check by each of the three opcodes.
        const CScript script{CScript() << sig << key << OP_CHECKSIGVERIFY << sig << key << OP_CHECKSIG << sig << OP_SWAP << key << OP_CHECKSIGADD << OP_2 << OP_EQUAL};
        for (const SigVersion sigversion : {SigVersion::TAPSCRIPT_C2, SigVersion::TAPSCRIPT}) {
            const bool known{c.counter != nullptr && (sigversion == SigVersion::TAPSCRIPT_C2 || c.key_size == 32)};
            const int64_t weight{sigversion == SigVersion::TAPSCRIPT_C2 ? c.weight : VALIDATION_WEIGHT_PER_SIGOP_PASSED};
            CountingChecker exact, short_by_one, discouraged;
            BOOST_CHECK_EQUAL(Run(script, sigversion, CHECKS * weight, exact), SCRIPT_ERR_OK);
            BOOST_CHECK_EQUAL(exact.schnorr + exact.shrincs + exact.p521, known ? CHECKS : 0);
            if (known) BOOST_CHECK_EQUAL(exact.*c.counter, CHECKS);
            // The charge comes before the check, so the last check is not made.
            BOOST_CHECK_EQUAL(Run(script, sigversion, CHECKS * weight - 1, short_by_one), SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT);
            BOOST_CHECK_EQUAL(short_by_one.schnorr + short_by_one.shrincs + short_by_one.p521, known ? CHECKS - 1 : 0);
            // Only keys of an unknown type are discouraged.
            BOOST_CHECK_EQUAL(Run(script, sigversion, CHECKS * weight, discouraged, FLAGS | SCRIPT_VERIFY_DISCOURAGE_UPGRADABLE_PUBKEYTYPE),
                              known ? SCRIPT_ERR_OK : SCRIPT_ERR_DISCOURAGE_UPGRADABLE_PUBKEYTYPE);
        }

        // An empty signature is not charged and not checked, whatever the key; a failed check fails the script.
        CountingChecker none, failing;
        const CScript empty_sig{CScript() << valtype{} << key << OP_CHECKSIG << OP_NOT};
        BOOST_CHECK_EQUAL(Run(empty_sig, SigVersion::TAPSCRIPT_C2, 0, none), SCRIPT_ERR_OK);
        BOOST_CHECK_EQUAL(none.schnorr + none.shrincs + none.p521, 0);
        if (c.counter != nullptr) {
            const valtype bad_sig{uint8_t(c.sig_first & 0xfe), 0x00};
            const ScriptError err{Run(CScript() << bad_sig << key << OP_CHECKSIG, SigVersion::TAPSCRIPT_C2, 1000, failing)};
            BOOST_CHECK(err == SCRIPT_ERR_SCHNORR_SIG || err == SCRIPT_ERR_SHRINCS_SIG || err == SCRIPT_ERR_P521_SIG);
            BOOST_CHECK_EQUAL(failing.*c.counter, 1);
        }
    }
    // An empty key fails in both leaf versions.
    for (const SigVersion sigversion : {SigVersion::TAPSCRIPT_C2, SigVersion::TAPSCRIPT}) {
        CountingChecker checker;
        BOOST_CHECK_EQUAL(Run(CScript() << valtype{1} << valtype{} << OP_CHECKSIG, sigversion, 1000, checker), SCRIPT_ERR_TAPSCRIPT_EMPTY_PUBKEY);
    }
}

// A checker that does not implement the new key types refuses their signatures, and a deferring
// checker passes them on.
BOOST_AUTO_TEST_CASE(checker_defaults)
{
    for (const size_t key_size : {size_t{32}, size_t{shrincs::PUBKEY_SIZE}, size_t{P521_PUBKEY_SIZE}}) {
        const CScript script{CScript() << valtype(key_size, 0x02) << OP_CHECKSIG << OP_NIP};
        // A dropped element, so that the witness brings the budget for one check of any key type.
        const valtype pad(300, 0x07);
        // The base checker sets no error of its own.
        BOOST_CHECK_EQUAL(Spend({pad, valtype{0x01}}, script, FLAGS, BaseSignatureChecker()), SCRIPT_ERR_UNKNOWN_ERROR);
        BOOST_CHECK_EQUAL(Spend({pad, valtype{}}, script, FLAGS, BaseSignatureChecker()), SCRIPT_ERR_EVAL_FALSE);

        CountingChecker counting;
        const DeferringSignatureChecker deferring{counting};
        BOOST_CHECK_EQUAL(Spend({pad, valtype{0x01}}, script, FLAGS, deferring), SCRIPT_ERR_OK);
        BOOST_CHECK_NE(Spend({pad, valtype{0x02}}, script, FLAGS, deferring), SCRIPT_ERR_OK);
        BOOST_CHECK_EQUAL(counting.schnorr, key_size == 32 ? 2 : 0);
        BOOST_CHECK_EQUAL(counting.shrincs, key_size == shrincs::PUBKEY_SIZE ? 2 : 0);
        BOOST_CHECK_EQUAL(counting.p521, key_size == P521_PUBKEY_SIZE ? 2 : 0);
    }
}

// The signature message of a P2MR spend is Taproot's, so it needs the spent outputs. Without them a
// check of any key type fails (and does not assert), and with them it reaches verification.
BOOST_AUTO_TEST_CASE(transaction_checker)
{
    struct Case {
        size_t key_size;
        size_t sig_size;
        ScriptError hashtype_error, sig_error, size_error;
    };
    const Case cases[]{
        {32, 64, SCRIPT_ERR_SCHNORR_SIG_HASHTYPE, SCRIPT_ERR_SCHNORR_SIG, SCRIPT_ERR_SCHNORR_SIG_SIZE},
        {shrincs::PUBKEY_SIZE, shrincs::SignatureSize(1), SCRIPT_ERR_SHRINCS_SIG_HASHTYPE, SCRIPT_ERR_SHRINCS_SIG, SCRIPT_ERR_SHRINCS_SIG_SIZE},
        {shrincs::PUBKEY_SIZE, shrincs::STATELESS_SIGNATURE_SIZE, SCRIPT_ERR_SHRINCS_SIG_HASHTYPE, SCRIPT_ERR_SHRINCS_SIG, SCRIPT_ERR_SHRINCS_SIG_SIZE},
        {P521_PUBKEY_SIZE, P521_SIGNATURE_SIZE, SCRIPT_ERR_P521_SIG_HASHTYPE, SCRIPT_ERR_P521_SIG, SCRIPT_ERR_P521_SIG_SIZE},
    };
    for (const Case& c : cases) {
        const CScript script{CScript() << valtype(c.key_size, 0x02) << OP_CHECKSIG};
        valtype sig(c.sig_size, 0x01);
        if (c.sig_size == shrincs::STATELESS_SIGNATURE_SIZE) sig[0] = SHRINCS_STATELESS_INDICATOR;
        const auto [script_pubkey, witness_stack]{SingleLeaf({sig}, script, TAPROOT_LEAF_TAPSCRIPT_C2)};
        const CScriptWitness witness{witness_stack};

        CMutableTransaction tx;
        tx.vin.resize(1);
        tx.vin[0].scriptWitness = witness;
        tx.vout.emplace_back(1, CScript() << OP_1);
        const CAmount amount{2};

        const auto spend{[&](const PrecomputedTransactionData& txdata, const CScriptWitness& wit) {
            const MutableTransactionSignatureChecker checker{&tx, 0, amount, txdata, MissingDataBehavior::FAIL};
            ScriptError err;
            BOOST_CHECK(!VerifyScript(CScript(), script_pubkey, &wit, FLAGS, checker, &err));
            return err;
        }};

        PrecomputedTransactionData without_spent_outputs;
        without_spent_outputs.Init(tx, {});
        BOOST_CHECK_EQUAL(spend(without_spent_outputs, witness), c.hashtype_error);

        PrecomputedTransactionData with_spent_outputs;
        with_spent_outputs.Init(tx, {CTxOut{amount, script_pubkey}});
        BOOST_CHECK(with_spent_outputs.m_bip341_taproot_ready);
        BOOST_CHECK_EQUAL(spend(with_spent_outputs, witness), c.sig_error);

        // One byte more is a hash type: SIGHASH_DEFAULT may not be explicit, an undefined one fails,
        // and a defined one reaches verification. Two bytes more is no signature.
        const auto with_suffix{[&](std::initializer_list<unsigned char> suffix) {
            std::vector<valtype> stack{witness_stack};
            stack[0].insert(stack[0].end(), suffix);
            return spend(with_spent_outputs, CScriptWitness{stack});
        }};
        BOOST_CHECK_EQUAL(with_suffix({SIGHASH_DEFAULT}), c.hashtype_error);
        BOOST_CHECK_EQUAL(with_suffix({0x04}), c.hashtype_error);
        BOOST_CHECK_EQUAL(with_suffix({SIGHASH_ALL}), c.sig_error);
        BOOST_CHECK_EQUAL(with_suffix({SIGHASH_ALL, SIGHASH_ALL}), c.size_error);
        // SIGHASH_SINGLE without an output at the input's index.
        tx.vout.clear();
        PrecomputedTransactionData without_outputs;
        without_outputs.Init(tx, {CTxOut{amount, script_pubkey}});
        {
            std::vector<valtype> stack{witness_stack};
            stack[0].push_back(SIGHASH_SINGLE);
            BOOST_CHECK_EQUAL(spend(without_outputs, CScriptWitness{stack}), c.hashtype_error);
        }
    }
}

// A signature check in a branch that is not taken is neither charged nor made, whatever the
// signature looks like.
BOOST_AUTO_TEST_CASE(untaken_branch_checks)
{
    const valtype key(shrincs::PUBKEY_SIZE, 0x02);
    const valtype stateful{0x01, 0x00};
    valtype stateless{SHRINCS_STATELESS_INDICATOR, 0x01};
    valtype huge(5777, 0x00);
    huge[0] = SHRINCS_STATELESS_INDICATOR;

    for (const valtype& dead_sig : {stateless, huge}) {
        // The branch alone, with no budget at all.
        CountingChecker alone;
        const CScript dead{CScript() << OP_0 << OP_IF << dead_sig << key << OP_CHECKSIG << OP_ENDIF << OP_1};
        BOOST_CHECK_EQUAL(Run(dead, SigVersion::TAPSCRIPT_C2, 0, alone), SCRIPT_ERR_OK);
        BOOST_CHECK_EQUAL(alone.shrincs, 0);

        // An executed stateful check leaves less than 750; the dead branch adds nothing to its charge.
        const CScript mixed{CScript() << stateful << key << OP_CHECKSIGVERIFY << OP_0 << OP_IF << dead_sig << key << OP_CHECKSIG << OP_ENDIF << OP_1};
        CountingChecker exact, short_by_one;
        BOOST_CHECK_EQUAL(Run(mixed, SigVersion::TAPSCRIPT_C2, VALIDATION_WEIGHT_SHRINCS_STATEFUL, exact), SCRIPT_ERR_OK);
        BOOST_CHECK_EQUAL(exact.shrincs, 1);
        BOOST_CHECK_EQUAL(Run(mixed, SigVersion::TAPSCRIPT_C2, VALIDATION_WEIGHT_SHRINCS_STATEFUL - 1, short_by_one), SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT);
        BOOST_CHECK_EQUAL(short_by_one.shrincs, 0);
    }
}

// A secp256k1 key whose x coordinate equals the field size is not looked at when the signature is
// empty, and a non-empty signature with it reaches the check and fails the script.
BOOST_AUTO_TEST_CASE(secp256k1_key_at_field_size)
{
    valtype p(32, 0xff);
    p[27] = 0xfe;
    p[30] = 0xfc;
    p[31] = 0x2f;

    CountingChecker empty_checker;
    const CScript empty_sig{CScript() << valtype{} << p << OP_CHECKSIG << OP_NOT};
    BOOST_CHECK_EQUAL(Run(empty_sig, SigVersion::TAPSCRIPT_C2, 0, empty_checker), SCRIPT_ERR_OK);
    BOOST_CHECK_EQUAL(empty_checker.schnorr + empty_checker.shrincs + empty_checker.p521, 0);

    CountingChecker control_checker;
    const valtype sig(64, 0x00);
    BOOST_CHECK_EQUAL(Run(CScript() << sig << p << OP_CHECKSIG, SigVersion::TAPSCRIPT_C2, VALIDATION_WEIGHT_PER_SIGOP_PASSED, control_checker), SCRIPT_ERR_SCHNORR_SIG);
    BOOST_CHECK_EQUAL(control_checker.schnorr, 1);
}

// One leaf with a 32-, a 48- and a 66-byte key is charged the sum of the three, exactly.
BOOST_AUTO_TEST_CASE(mixed_key_exact_weight)
{
    const valtype key32(32, 0x02), key48(shrincs::PUBKEY_SIZE, 0x02), key66(P521_PUBKEY_SIZE, 0x02);
    const valtype sig32{0x01, 0x00}, sig66{0x01, 0x00};
    struct Case {
        valtype sig48;
        int64_t total;
    };
    const Case cases[]{
        {{0x01, 0x00}, VALIDATION_WEIGHT_PER_SIGOP_PASSED + VALIDATION_WEIGHT_SHRINCS_STATEFUL + VALIDATION_WEIGHT_P521},
        {{SHRINCS_STATELESS_INDICATOR, 0x01}, VALIDATION_WEIGHT_PER_SIGOP_PASSED + VALIDATION_WEIGHT_SHRINCS_STATELESS + VALIDATION_WEIGHT_P521},
    };
    BOOST_CHECK_EQUAL(cases[0].total, 411);
    BOOST_CHECK_EQUAL(cases[1].total, 1001);
    for (const Case& c : cases) {
        const CScript script{CScript() << sig32 << key32 << OP_CHECKSIGVERIFY << c.sig48 << key48 << OP_CHECKSIGVERIFY << sig66 << key66 << OP_CHECKSIG};
        CountingChecker exact, short_by_one;
        BOOST_CHECK_EQUAL(Run(script, SigVersion::TAPSCRIPT_C2, c.total, exact), SCRIPT_ERR_OK);
        BOOST_CHECK_EQUAL(exact.schnorr, 1);
        BOOST_CHECK_EQUAL(exact.shrincs, 1);
        BOOST_CHECK_EQUAL(exact.p521, 1);
        BOOST_CHECK_EQUAL(Run(script, SigVersion::TAPSCRIPT_C2, c.total - 1, short_by_one), SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT);
        BOOST_CHECK_EQUAL(short_by_one.p521, 0);
    }
}

BOOST_AUTO_TEST_SUITE_END()
