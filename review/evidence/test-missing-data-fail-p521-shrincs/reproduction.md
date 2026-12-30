# Reproduction — Add unit test for MissingDataBehavior::FAIL in P-521 and SHRINCS signature checks

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/script_tests.cpp`

## Cited source locations

- `src/script/interpreter.h:334-341` — FND-337076
- `src/script/interpreter.cpp:1590-1600` — FND-337076
- `src/script/interpreter.cpp:1884-1903` — FND-337076
- `src/script/interpreter.cpp:1906-1928` — FND-337076
- `src/script/interpreter.cpp:368-423` — FND-337076
- `src/test/script_tests.cpp:1660-1706` — FND-337076
- `src/test/script_tests.cpp:129-151` — FND-337076
- `src/test/pq_script_assets_tests.cpp:49-63` — FND-337076
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-337076
- `src/test/p521_tests.cpp:120-159` — FND-337076
- `src/test/shrincs_tests.cpp:134-189` — FND-337076
- `src/test/large_stack_item_tests.cpp:35-48` — FND-337076
- `src/script/sign.cpp:40-52` — FND-337076
- `src/script/sign.cpp:859-874` — FND-337076
- `src/psbt.cpp:576-584` — FND-337076
- `src/test/transaction_tests.cpp:87-100` — FND-337076
- `src/test/fuzz/script_flags.cpp:50-62` — FND-337076

## Suggested fix for FND-337076

Add a unit test that builds GenericTransactionSignatureChecker without transaction data and with MissingDataBehavior::FAIL, calls CheckP521Signature and CheckShrincsSignature with valid-length signatures, and asserts that both return false. A second case with unready precomputed transaction data would cover the other FAIL route.
