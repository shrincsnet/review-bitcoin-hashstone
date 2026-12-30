// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <primitives/transaction.h>
#include <pubkey.h>
#include <script/interpreter.h>
#include <script/script.h>
#include <script/script_error.h>
#include <script/sigcache.h>
#include <streams.h>
#include <test/data/pq_script_assets.json.h>
#include <test/util/json.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>
#include <univalue.h>

#include <string>
#include <vector>

script_verify_flags ParseScriptFlags(std::string strFlags);

namespace {

/** Flags whose presence changes these spends. The others are always as the entry lists them. */
constexpr script_verify_flags VARIED{SCRIPT_VERIFY_P2SH | SCRIPT_VERIFY_WITNESS | SCRIPT_VERIFY_TAPROOT |
                                     SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_TAPSCRIPT_C2};

/** Every combination of the VARIED flags that a chain can have. */
std::vector<script_verify_flags> VariedCombinations()
{
    const script_verify_flags bits[]{SCRIPT_VERIFY_P2SH, SCRIPT_VERIFY_WITNESS, SCRIPT_VERIFY_TAPROOT,
                                     SCRIPT_VERIFY_P2MR, SCRIPT_VERIFY_TAPSCRIPT_C2};
    std::vector<script_verify_flags> ret;
    for (unsigned i = 0; i < (1u << std::size(bits)); ++i) {
        script_verify_flags f{SCRIPT_VERIFY_NONE};
        for (size_t b = 0; b < std::size(bits); ++b) {
            if (i & (1u << b)) f |= bits[b];
        }
        if ((f & SCRIPT_VERIFY_WITNESS) && !(f & SCRIPT_VERIFY_P2SH)) continue;
        if ((f & SCRIPT_VERIFY_TAPROOT) && !(f & SCRIPT_VERIFY_WITNESS)) continue;
        if ((f & SCRIPT_VERIFY_P2MR) && !(f & SCRIPT_VERIFY_WITNESS)) continue;
        if ((f & SCRIPT_VERIFY_TAPSCRIPT_C2) && !(f & SCRIPT_VERIFY_TAPROOT)) continue;
        ret.push_back(f);
    }
    return ret;
}

bool Verify(const UniValue& spend, CMutableTransaction mtx, const std::vector<CTxOut>& prevouts, size_t idx,
            script_verify_flags flags, SignatureCache& cache, ScriptError& err)
{
    mtx.vin[idx].scriptSig = CScript{};
    const auto script_sig{ParseHex(spend["scriptSig"].get_str())};
    mtx.vin[idx].scriptSig = CScript(script_sig.begin(), script_sig.end());
    std::vector<std::vector<unsigned char>> stack;
    for (const UniValue& item : spend["witness"].getValues()) stack.push_back(ParseHex(item.get_str()));
    mtx.vin[idx].scriptWitness = CScriptWitness{stack};
    const CTransaction tx{mtx};
    PrecomputedTransactionData txdata;
    txdata.Init(tx, std::vector<CTxOut>(prevouts));
    CachingTransactionSignatureChecker checker{&tx, static_cast<unsigned>(idx), prevouts[idx].nValue, /*storeIn=*/false, cache, txdata};
    return VerifyScript(tx.vin[idx].scriptSig, prevouts[idx].scriptPubKey, &tx.vin[idx].scriptWitness, flags, checker, &err);
}

} // namespace

BOOST_AUTO_TEST_SUITE(pq_script_assets_tests)

/**
 * Spends of P2TR and P2MR outputs under the deployments of this branch, as its feature_*.py
 * tests make them with --dumpassets. A valid spend stays valid under every subset
 * of its flags (each rule is a soft fork); an invalid one fails under every superset, with
 * the listed error under its own flags.
 */
BOOST_AUTO_TEST_CASE(pq_script_assets)
{
    SignatureCache cache{DEFAULT_SIGNATURE_CACHE_BYTES};
    const auto combinations{VariedCombinations()};
    const UniValue tests{read_json(json_tests::pq_script_assets)};
    BOOST_REQUIRE(tests.size() > 0);
    for (const UniValue& test : tests.getValues()) {
        const std::string comment{test["comment"].get_str()};
        CMutableTransaction mtx;
        SpanReader{ParseHex(test["tx"].get_str())} >> TX_NO_WITNESS(mtx);
        std::vector<CTxOut> prevouts;
        for (const UniValue& p : test["prevouts"].getValues()) {
            CTxOut txout;
            SpanReader{ParseHex(p.get_str())} >> txout;
            prevouts.push_back(txout);
        }
        BOOST_REQUIRE_EQUAL(prevouts.size(), mtx.vin.size());
        const size_t idx{static_cast<size_t>(test["index"].getInt<int64_t>())};
        const script_verify_flags test_flags{ParseScriptFlags(test["flags"].get_str())};
        const bool success{test.exists("success")};
        const UniValue& spend{success ? test["success"] : test["failure"]};

        ScriptError err;
        const bool own{Verify(spend, mtx, prevouts, idx, test_flags, cache, err)};
        BOOST_CHECK_MESSAGE(own == success, comment);
        if (!success) {
            BOOST_CHECK_MESSAGE(ScriptErrorString(err) == test["error"].get_str(),
                                comment + ": " + ScriptErrorString(err));
            // "requires" names every deployment whose rules make the spend fail: without the
            // others it fails the same way, so an implementation of only those can check it.
            script_verify_flags required{SCRIPT_VERIFY_NONE};
            for (const UniValue& name : test["requires"].getValues()) required |= ParseScriptFlags(name.get_str());
            const script_verify_flags deployments{SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_TAPSCRIPT_C2};
            BOOST_CHECK_MESSAGE(!Verify(spend, mtx, prevouts, idx, test_flags & ~(deployments & ~required), cache, err), comment + " (only required deployments)");
            BOOST_CHECK_MESSAGE(ScriptErrorString(err) == test["error"].get_str(),
                                comment + " (only required deployments): " + ScriptErrorString(err));
        }
        for (const script_verify_flags varied : combinations) {
            const script_verify_flags flags{(test_flags & ~VARIED) | varied};
            if (success && (flags & test_flags) == flags) {
                BOOST_CHECK_MESSAGE(Verify(spend, mtx, prevouts, idx, flags, cache, err), comment + " (subset of flags)");
            }
            if (!success && (flags & test_flags) == test_flags) {
                BOOST_CHECK_MESSAGE(!Verify(spend, mtx, prevouts, idx, flags, cache, err), comment + " (superset of flags)");
            }
        }
    }
}

/**
 * Numeric opcodes decode their operands as 4-byte numbers, whatever the element size limit of
 * the leaf version is. A 0xc2 leaf allows elements far above 520 bytes, so such an element
 * must still fail in OP_NOT, OP_0NOTEQUAL, OP_ADD and OP_NUMEQUAL.
 */
BOOST_AUTO_TEST_CASE(c2_numeric_opcodes_reject_oversized_items)
{
    SignatureCache cache{DEFAULT_SIGNATURE_CACHE_BYTES};
    const script_verify_flags flags{SCRIPT_VERIFY_P2SH | SCRIPT_VERIFY_WITNESS | SCRIPT_VERIFY_TAPROOT |
                                    SCRIPT_VERIFY_TAPSCRIPT_C2};

    // Spend a single-leaf output whose leaf (version 0xc2) is `leaf`, passing `arg` as the only stack argument.
    const auto spend_leaf = [&](const CScript& leaf, const std::vector<unsigned char>& arg, ScriptError& err) {
        const XOnlyPubKey internal{ParseHex("79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798")};
        const uint256 leaf_hash{ComputeTapleafHash(static_cast<uint8_t>(0xc2), std::span<const unsigned char>{leaf.data(), leaf.size()})};
        const auto tweaked{internal.CreateTapTweak(&leaf_hash)};
        BOOST_REQUIRE(tweaked.has_value());
        const std::vector<unsigned char> output_key(tweaked->first.begin(), tweaked->first.end());
        const CScript script_pub_key{CScript() << OP_1 << output_key};

        std::vector<unsigned char> control{static_cast<unsigned char>(0xc2 | (tweaked->second ? 1 : 0))};
        control.insert(control.end(), internal.begin(), internal.end());
        const std::vector<unsigned char> leaf_bytes(leaf.begin(), leaf.end());

        CMutableTransaction mtx;
        mtx.vin.resize(1);
        mtx.vout.resize(1);
        mtx.vout[0].nValue = 1000;
        mtx.vin[0].scriptWitness = CScriptWitness{std::vector<std::vector<unsigned char>>{arg, leaf_bytes, control}};
        const CTransaction tx{mtx};
        const std::vector<CTxOut> prevouts{CTxOut{100000, script_pub_key}};
        PrecomputedTransactionData txdata;
        txdata.Init(tx, std::vector<CTxOut>(prevouts));
        CachingTransactionSignatureChecker checker{&tx, 0, prevouts[0].nValue, /*storeIn=*/false, cache, txdata};
        return VerifyScript(tx.vin[0].scriptSig, script_pub_key, &tx.vin[0].scriptWitness, flags, checker, &err);
    };

    const std::vector<std::pair<std::string, CScript>> leaves{
        {"OP_NOT", CScript() << OP_NOT << OP_DROP << OP_1},
        {"OP_0NOTEQUAL", CScript() << OP_0NOTEQUAL << OP_DROP << OP_1},
        {"OP_ADD", CScript() << OP_1 << OP_ADD << OP_DROP << OP_1},
        {"OP_NUMEQUAL", CScript() << OP_1 << OP_NUMEQUAL << OP_DROP << OP_1},
    };

    const std::vector<unsigned char> small_item{0x01, 0x02, 0x03, 0x04};
    for (const auto& [name, leaf] : leaves) {
        ScriptError err{SCRIPT_ERR_OK};
        // A 4-byte number is fine, so the leaf itself is valid.
        BOOST_CHECK_MESSAGE(spend_leaf(leaf, small_item, err), name + " with a 4-byte item: " + ScriptErrorString(err));
        for (const size_t size : {600u, 6000u}) {
            err = SCRIPT_ERR_OK;
            const std::vector<unsigned char> big_item(size, 0x01);
            BOOST_CHECK_MESSAGE(!spend_leaf(leaf, big_item, err), name + " with a " + std::to_string(size) + "-byte item");
            BOOST_CHECK_MESSAGE(err != SCRIPT_ERR_OK, name + " with a " + std::to_string(size) + "-byte item sets an error");
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()
