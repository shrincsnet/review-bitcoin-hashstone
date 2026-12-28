# Reproduction — Add SHRINCS length, parameter-bound and mixed-charge vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/data/shrincs_vectors.json`

## Cited source locations

- `bip-tapscript-c2.md:154-159` — FND-195500
- `bip-tapscript-c2.md:190-222` — FND-195500
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-195500
- `bip-tapscript-c2/test-vectors.json:11-15` — FND-195500
- `bip-tapscript-c2/test-vectors.json:37-42` — FND-195500
- `bip-tapscript-c2/test-vectors.json:89-89` — FND-195500
- `src/script/interpreter.cpp:378-408` — FND-195500
- `src/script/interpreter.cpp:1905-1928` — FND-195500
- `src/script/interpreter.cpp:2143-2147` — FND-195500
- `src/script/script.h:81-83` — FND-195500
- `src/crypto/shrincs.cpp:335-341` — FND-195500
- `src/crypto/shrincs.cpp:343-361` — FND-195500
- `test/functional/feature_tapscript_c2.py:338-352` — FND-195500
- `test/functional/feature_tapscript_c2.py:400-402` — FND-195500
- `src/test/data/pq_script_assets.json:1-7490` — FND-195500
- `bip-tapscript-c2.md:203-216` (`Signature check steps 5 to 8 (32-bit-capped S at L206-208 and S/S+1 split at L209-213)`) — FND-196409
- `bip-tapscript-c2/test-vectors.json:1-202` (`all 200 tapscript-c2 vector entries (rows 6-7 at L8-9, rows 9-11 at L11-13, rows 34-35 at L36-37, ro`) — FND-196409
- `src/test/data/pq_script_assets.json:1-7490` (`all 168 script-asset entries (identical blob at PR 7; rows 6-7 at L126-167, rows 9-11 at L188-248, r`) — FND-196409
- `src/crypto/shrincs.cpp:48-55` (`FXMSS_HEIGHT, FXMSS_INDEX_BITS (32), and STATEFUL_SIGNATURE_SIZE_MAX static_assert`) — FND-196409
- `src/crypto/shrincs.cpp:335-387` (`shrincs::SignatureSize and shrincs::Verify (identical blob at PR 7; exact size check at L361)`) — FND-196409
- `src/test/shrincs_tests.cpp:81-126` (`PR 6 leaf_index_of_four_bytes (L81-94), signature_size (L98-110), and malformed_input (L112-126)`) — FND-196409
- `src/test/data/shrincs_vectors.json:1-354` (`all 44 unit vectors (0 rows at depths 33..62; 7 valid deep rows at L130-169 and L330-345)`) — FND-196409
- `src/test/shrincs_tests.cpp:87-132` (`PR 7 leaf_index_of_four_bytes (L87-100), signature_size (L104-116), and malformed_input (L118-132)`) — FND-196409
- `src/script/interpreter.cpp:1823-1828` (`GenericTransactionSignatureChecker::VerifyShrincsSignature (forwards stripped sig unchanged to shrin`) — FND-196409
- `src/script/interpreter.cpp:1905-1928` (`GenericTransactionSignatureChecker::CheckShrincsSignature (S or S+1 check at L1913-1914)`) — FND-196409
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets Boost test case`) — FND-196409
- `src/script/script_error.cpp:104-109` (`ScriptErrorString mappings for SCRIPT_ERR_SHRINCS_SIG_SIZE, SCRIPT_ERR_SHRINCS_SIG_HASHTYPE, and SCR`) — FND-196409
- `test/functional/feature_tapscript_c2.py:120-133` (`ShrincsKey helper (default unbalanced depth 24)`) — FND-196409
- `test/functional/feature_tapscript_c2.py:238-356` (`TapscriptC2Test SHRINCS key setup (depth 24 and 255) and OP_CHECKSIG cases (L338-356)`) — FND-196409
- `test/functional/feature_p2mr.py:294-319` (`shrincs_keys P2MR 0xc2 test (depth-4 key, counters 0 and 1, stateless, and depth-1 invalid signature`) — FND-196409
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1-1691` (`153 P-521/SHRINCS Core-vs-rbitcoin interop results`) — FND-196409
- `contrib/hashstone-vectors/results/2026-12-21.json:1-728` (`104 Hashcover Core-vs-rbitcoin interop results`) — FND-196409
- `src/crypto/shrincs.cpp:335-381` (`SHRINCSnet node shrincs::Verify (64-bit leaf_index_size at L356 and exact length check at L359 deriv`) — FND-196409
- `contrib/hashstone-vectors/results/2026-12-21.json:250-250` (`only depth/index shared case depth21 accept`) — FND-189076
- `contrib/hashstone-vectors/README.md:1-10` (`cross-impl compare scope`) — FND-189076
- `src/crypto/shrincs.cpp:296-304` (`Grind counter and sum 240 reject`) — FND-189076
- `src/crypto/shrincs.cpp:365-370` (`32-bit index width and leaf_index bound`) — FND-189076
- `bip-tapscript-c2/test-vectors.json:39-47` (`c2/mix_stateful rows 37-38, mix_stateless rows 39-40 and c2/add2 rows 43-45`) — FND-196756
- `src/test/data/pq_script_assets.json:773-870` (`c2/mix_stateful rows 37-38 and mix_stateless rows 39-40`) — FND-196756
- `src/test/data/pq_script_assets.json:912-976` (`c2/add2 rows 43-45, the only rows with two 48-byte keys`) — FND-196756
- `src/script/interpreter.cpp:378-397` (`EvalChecksigTapscript: charge selected from each check's own sig[0]`) — FND-196756
- `test/functional/feature_tapscript_c2.py:248-274` (`drain(), mix_stateful/mix_stateless and the add2 and hybrid leaves`) — FND-196756
- `test/functional/feature_tapscript_c2.py:400-438` (`exact-budget mix attempts and the add2 attempts`) — FND-196756
- `test/functional/feature_p2mr.py:294-318` (`shrincs_keys: single SHRINCS checks and SHRINCS plus secp256k1`) — FND-196756

## Suggested fix for FND-195500

Add failing rows with a 48-byte key and enough budget: 5,777-byte and 5,778-byte items whose first byte is not 255, for example 254 and 0, each recording the size error after a 160 charge. A pair with budget exactly 160 and 159 would test the charge.

## Suggested fix for FND-196409

Add rejected depth-33 (1,064- and 1,065-byte), depth 41-56, and depth-255 (4,619-byte) entries to both vector files, add a depth 33-62 row to src/test/data/shrincs_vectors.json, and lower the leaf_index_of_four_bytes filter to depth 33.

## Suggested fix for FND-189076

Add shared cases isolating each bound: index exactly at the limit, digit sums just below and above 240, and valid counters of zero and above 255.

## Suggested fix for FND-196756

Add one 0xc2 leaf with a stateful then a stateless SHRINCS check, and the reverse, plus one with two stateless checks, each at a budget of exactly 0 and -1; record them in pq_script_assets.json, test-vectors.json and feature_tapscript_c2.py.
