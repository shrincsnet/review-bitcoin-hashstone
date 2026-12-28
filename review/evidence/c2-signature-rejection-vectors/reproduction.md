# Reproduction — Add leaf-0xc2 signature rejection vectors for BIP340, stateless SHRINCS and depth-0 SHRINCS

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:676-696` (`entries 32 (valid BIP340 signature) and 33 (SHRINCS signature, size error), the only 0xc2 single-key`) — FND-193121
- `src/test/data/pq_script_assets.json:2814-3065` (`entries 87, 94, 99: the only 'Invalid Schnorr signature' rows, P2MR spends of leaf 0xc0`) — FND-193121
- `src/script/interpreter.cpp:399-402` (`EvalChecksigTapscript: a 32-byte key goes to CheckSchnorrSignature for 0xc0 and 0xc2`) — FND-193121
- `src/script/interpreter.cpp:1856-1881` (`CheckSchnorrSignature: size, hash type, then VerifySchnorrSignature (line 1879)`) — FND-193121
- `test/functional/feature_tapscript_c2.py:394-398` (`32-byte key cases: valid BIP340 signature, SHRINCS signature (size error); no wrong BIP340 signature`) — FND-193121
- `test/functional/feature_p2mr.py:186-222` (`ERR_SIG cases on trees 'secp' and 'leaf', leaf version 0xc0 (asserted at line 214)`) — FND-193121
- `test/functional/test_framework/script_assets.py:7-10` (`recorded spends are meant for another implementation to check without a node`) — FND-193121
- `bip-tapscript-c2.md:216-217` (`step 8: verify the signature; secp256k1 by BIP340 Verify`) — FND-193121
- `bip-tapscript-c2/test-vectors.json:195-196` (`entries 193 (three valid signatures, EVAL_FALSE) and 194 (empty signatures, EVAL_FALSE), the closest`) — FND-193121
- `src/test/data/pq_script_assets.json:1-20` — FND-192331
- `src/script/interpreter.cpp:1913-1920` — FND-192331
- `src/test/data/pq_script_assets.json:3080-3142` — FND-198823
- `src/test/data/pq_script_assets.json:3274-3316` — FND-198823
- `src/test/pq_script_assets_tests.cpp:94-110` — FND-198823
- `src/script/interpreter.cpp:2240-2251` — FND-198823
- `bip-0360.mediawiki:229-231` — FND-198823
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:163-187` — FND-198823
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1598-1609` — FND-198823
- `bip-0360/ref-impl/common/tests/data/p2mr_construction.json:34-53` — FND-198823
- `bip-tapscript-c2/test-vectors.json:88-98` — FND-198823
- `bip-0360/ref-impl/common/tests/data/p2mr_pqc_construction.json:1-252` — FND-198823

## Suggested fix for FND-193121

Add 0xc2 vectors, and matching functional test cases, with a 64-byte BIP340 signature over the wrong message under a 32-byte key, expected to fail with an invalid Schnorr signature: one each for OP_CHECKSIG, OP_CHECKSIGVERIFY and OP_CHECKSIGADD, and a 65-byte variant with an explicit hash type.

## Suggested fix for FND-192331

Add one failure vector to both bip-tapscript-c2/test-vectors.json and src/test/data/pq_script_assets.json containing a valid stateless SHRINCS signature (indicator 0xff, 5,777 bytes) with an appended 0x00 byte, expecting the error string Invalid SHRINCS signature hash type.

## Suggested fix for FND-198823

Add two depth-0 P2MR 0xc2 SHRINCS rows with a 1-byte control block c3: one valid spend expecting success and one altered signature expecting Invalid SHRINCS signature. Add them to the asset file and generator.
