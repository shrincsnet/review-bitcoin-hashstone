# Reproduction — Add OP_CODESEPARATOR vectors for leaf 0xc2 with non-default sighash and 32-byte keys

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:400-420` (`c2/codesep rows 19 and 20`) — FND-342149
- `src/test/data/pq_script_assets.json:7181-7201` (`p521/tapscript codesep rows 153 and 154`) — FND-342149
- `src/script/interpreter.cpp:1632-1684` (`SignatureHashSchnorr`) — FND-342149
- `test/functional/feature_tapscript_c2.py:373-375` (`c2 codesep functional attempts`) — FND-342149
- `test/functional/feature_p521_tapscript.py:287-291` (`p521 codesep functional attempts`) — FND-342149
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1-20` (`interop p521 results`) — FND-342149
- `src/test/data/pq_script_assets.json:393-709` (`rows 19-20 (c2/codesep, 48-byte SHRINCS) and rows 32-33 (c2/xonly, 32-byte key, no OP_CODESEPARATOR)`) — FND-343047
- `src/test/data/pq_script_assets.json:7174-7214` (`rows 153-154 (p521/tapscript, 66-byte P-521 OP_CODESEPARATOR)`) — FND-343047
- `bip-tapscript-c2/test-vectors.json:21-35` (`rows 19-20 (c2/codesep, 48-byte) and rows 32-33 (c2/xonly, 32-byte); only 128-129 also use OP_CODESE`) — FND-343047
- `src/script/interpreter.cpp:368-403` (`EvalChecksigTapscript routes 32-byte keys in TAPSCRIPT and TAPSCRIPT_C2 to CheckSchnorrSignature`) — FND-343047
- `src/script/interpreter.cpp:1603-1688` (`SignatureHashSchnorr writes tapleaf_hash, key_version (default 0) and m_codeseparator_pos for IsTaps`) — FND-343047
- `src/script/interpreter.cpp:1856-1881` (`CheckSchnorrSignature calls SignatureHashSchnorr and VerifySchnorrSignature`) — FND-343047
- `test/functional/feature_tapscript_c2.py:316-396` (`codesep leaf uses 48-byte ShrincsKey (L316, L373-375); xonly leaf has no OP_CODESEPARATOR (L279, L39`) — FND-343047
- `src/test/large_stack_item_tests.cpp:35-48` (`MockChecker::CheckSchnorrSignature ignores execdata and checks only sig[0] & 1`) — FND-343047
- `bip-tapscript-c2.md:225-240` (`0xc2 signature message defines codesep_pos for all key types including 32-byte secp256k1 (key_versio`) — FND-343047
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1036-1485` (`interop results include codesep cases only for SHRINCS and P-521`) — FND-343047

## Suggested fix for FND-342149

Add success and wrong-position failure vectors to `src/test/data/pq_script_assets.json` (and the two functional tests) pairing an executed `OP_CODESEPARATOR` with explicit non-default sighash flags such as `SIGHASH_SINGLE`, `SIGHASH_NONE`, and `SIGHASH_ALL | SIGHASH_ANYONECANPAY` for both SHRINCS and P-521 keys.

## Suggested fix for FND-343047

Add a positive and negative `0xc2` vector pair to `src/test/data/pq_script_assets.json`, `bip-tapscript-c2/test-vectors.json`, and `test/functional/feature_tapscript_c2.py` running `OP_CODESEPARATOR` before a 32-byte x-only key check: one BIP340 signature bound to the executed position (valid) and one made for `0xffffffff` (rejected).
