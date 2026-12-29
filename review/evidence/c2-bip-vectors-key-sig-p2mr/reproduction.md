# Reproduction — Fill 0xc2 BIP test-vector gaps for key sizes, empty signatures, OP_EQUAL and P2MR control blocks

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:78-80` (`Design: a failed check of a non-empty signature terminates the script, as in BIP342`) — FND-187145
- `bip-tapscript-c2.md:176-216` (`Signature opcodes table and signature check steps 1-8`) — FND-187145
- `bip-tapscript-c2/test-vectors.json:5-196` (`Entry 18 (line 20, empty_ok, empty signature) and the 27 invalid entries with a 48-byte key (entries`) — FND-187145
- `bip-tapscript-c2/test-vectors.json:118-128` (`p521/tapscript entries 116, 120, 122, 124, 126: wrong non-empty signature under OP_CHECKSIG OP_NOT`) — FND-187145
- `bip-tapscript-c2.md:475-477` (`Security: validation time under the implementation assumption`) — FND-187145
- `bip-tapscript-c2.md:493-517` (`Test vectors: entry fields (error is Bitcoin Core's reason) and groups`) — FND-187145
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript: charge only for non-empty signatures, per-key-size checks returning false`) — FND-187145
- `src/test/pq_script_assets_tests.cpp:94-102` (`Verdict check and ScriptErrorString comparison for invalid rows`) — FND-187145
- `src/script/interpreter.cpp:1171-1215` (`OP_CHECKSIG, OP_CHECKSIGVERIFY and OP_CHECKSIGADD return false when EvalChecksig does (L1182, L1209)`) — FND-187145
- `src/script/script.h:66-83` (`VALIDATION_WEIGHT_PER_SIGOP_PASSED 50, VALIDATION_WEIGHT_P521 201, SHRINCS 160 and 750`) — FND-187145
- `src/script/sigcache.cpp:90-131` (`CachingTransactionSignatureChecker wrappers: Set only after a successful verification and only with `) — FND-187145
- `src/validation.cpp:2663-2676` (`ConnectBlock passes fJustCheck as cacheSigStore (mempool acceptance passes true at L432)`) — FND-187145
- `src/validation.cpp:432-432` (`Mempool CheckInputScripts with cacheSigStore true`) — FND-187145
- `src/test/data/pq_script_assets.json:373-392` (`Row 18, c2/empty_ok with an empty signature, the only 48-byte OP_NOT row`) — FND-187145
- `src/test/data/pq_script_assets.json:6927-7152` (`Rows 141, 145, 147, 149, 151: P-521 wrong non-empty signature under OP_CHECKSIG OP_NOT`) — FND-187145
- `test/functional/feature_tapscript_c2.py:269-361` (`empty_ok leaf (L269) attempted only with an empty signature (L361)`) — FND-187145
- `test/functional/feature_p521_tapscript.py:121-271` (`empty_ok leaf (L121) attempted with a non-empty invalid signature expecting ERR_SIG (L271)`) — FND-187145
- `bip-tapscript-c2.md:181-191` — FND-300297
- `bip-tapscript-c2/test-vectors.json:32-33` — FND-300297
- `src/script/interpreter.cpp:368-423` (`EvalChecksigTapscript`) — FND-300297
- `src/test/data/pq_script_assets.json:634-655` — FND-300297
- `src/test/tapscript_c2_tests.cpp:214-218` — FND-300297
- `test/functional/feature_tapscript_c2.py:280-391` — FND-300297
- `bip-tapscript-c2.md:114-115` — FND-302702
- `bip-tapscript-c2.md:152-170` — FND-302702
- `bip-tapscript-c2.md:192-202` — FND-302702
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-302702
- `src/script/interpreter.cpp:378-424` — FND-302702
- `src/script/interpreter.cpp:574-575` — FND-302702
- `src/script/interpreter.cpp:2056-2060` — FND-302702
- `src/script/interpreter.h:218-222` — FND-302702
- `src/script/script.h:33-34` — FND-302702
- `src/script/script.h:66-88` — FND-302702
- `src/test/tapscript_c2_tests.cpp:148-211` — FND-302702
- `test/functional/feature_tapscript_c2.py:243-244` — FND-302702
- `test/functional/feature_tapscript_c2.py:265-323` — FND-302702
- `test/functional/feature_tapscript_c2.py:383-423` — FND-302702
- `test/functional/feature_tapscript_c2.py:450-456` — FND-302702
- `src/test/data/pq_script_assets.json:1-7490` — FND-302702
- `src/test/fuzz/tapscript_c2.cpp:126-171` — FND-302702
- `src/test/large_stack_item_tests.cpp:162-206` — FND-302702
- `bip-tapscript-c2/test-vectors.json:20-197` (`test-vectors`) — FND-189181
- `src/test/data/pq_script_assets.json:380-7335` (`pq_script_assets`) — FND-189181
- `bip-tapscript-c2/test-vectors.json:88-98` (`p2mr/ rows 86-96, control byte 0xc3 at depths 0-2`) — FND-193974
- `bip-tapscript-c2.md:491-518` (`Test vectors: 200 spends, p2mr/ group of 16 leaves of version 0xc2`) — FND-193974
- `bip-0360.mediawiki:229-230` (`Control block length 1 + 32m, m in 0..128; last bit of c[0] must be 1`) — FND-193974
- `src/script/interpreter.cpp:2240-2251` (`VerifyWitnessProgram P2MR: control size, control bit, masked tapleaf hash, root, leaf execution`) — FND-193974
- `src/script/interpreter.h:267-268` (`P2MR_CONTROL_BASE_SIZE and P2MR_CONTROL_MAX_SIZE (1 + 32*128)`) — FND-193974
- `test/functional/feature_p2mr.py:186-201` (`Cleared-bit and bad-size cases built on the secp 0xc0 leaf`) — FND-193974
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-308666
- `bip-tapscript-c2.md:90-145` — FND-308666
- `bip-tapscript-c2.md:242-275` — FND-308666
- `bip-tapscript-c2.md:491-518` — FND-308666
- `src/script/interpreter.cpp:1010-1036` — FND-308666
- `src/script/interpreter.cpp:53-66` — FND-308666
- `src/script/interpreter.cpp:381-397` — FND-308666
- `src/script/interpreter.cpp:502-542` — FND-308666
- `src/script/interpreter.cpp:2018-2067` — FND-308666
- `src/script/interpreter.cpp:2133-2251` — FND-308666
- `bip-tapscript-c2/test-vectors.json:28-200` (`c2/unknown, c2/unknown_false, p521/sec1_67, p521/sec1_133, p521/sec1_67_false, p2mr/sec1_67`) — FND-308297
- `src/test/data/pq_script_assets.json:541-606` (`c2/unknown and c2/unknown_false`) — FND-308297
- `bip-tapscript-c2.md:150-202` (`Public key types and signature check steps 1-4`) — FND-308297
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript`) — FND-308297
- `src/script/script.h:105-217` (`OP_PUSHDATA1, OP_NOT and OP_CHECKSIG`) — FND-308297
- `src/script/interpreter.cpp:1046-1192` (`OP_NOT and OP_CHECKSIG`) — FND-308297

## Suggested fix for FND-187145

Add invalid SHRINCS entries with OP_CHECKSIG OP_NOT and a correctly sized wrong signature, stateful and stateless, and the same attempt on the empty_ok leaf of feature_tapscript_c2.py.

## Suggested fix for FND-300297

Add a `failure` vector running `OP_0 OP_CHECKSIG OP_NOT` (or `OP_1 OP_0 OP_CHECKSIGADD`) with an empty signature to `bip-tapscript-c2/test-vectors.json`, `pq_script_assets.json`, `feature_tapscript_c2.py`, and `tapscript_c2_tests.cpp`, matching the `OP_NOT` pattern in `c2/empty_ok` and `c2/unknown_false`.

## Suggested fix for FND-302702

Add cases for non-empty key sizes 1, 16, and 31, checking the 50-unit charge, zero checker calls, and the discouragement error with the flag set, as the existing unknown-size cases do.

## Suggested fix for FND-189181

Add to `bip-tapscript-c2/test-vectors.json` and `src/test/data/pq_script_assets.json` a 32-byte key 0xc2 `OP_CHECKSIGVERIFY` failure vector with an empty signature, plus exact zero-margin budget success vectors for empty signatures on 32-byte and 48-byte keys.

## Suggested fix for FND-193974

Add three P2MR rows with leaf version 0xc2: control byte 0xc2 expecting the control-bit error, a depth-129 control block expecting the control-size error, and a valid depth-128 spend.

## Suggested fix for FND-308666

Add two successful spends. Compare the 6,000-byte element with its 5,999-byte prefix, then compare the result with OP_0. Repeat with two equal elements and OP_1. Recompute the output commitment for each script.

## Suggested fix for FND-308297

Qualify all five comments with `non-empty`. Keep the witnesses and expected results unchanged.
