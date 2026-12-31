# Reproduction — Add valid SHRINCS signature vectors with WOTS+C counter 0

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` (`all 168 rows; 14 valid stateful SHRINCS signatures in passing rows, counters 17 to 281`) — FND-366617
- `src/test/data/pq_script_assets.json:228-248` (`row 11, c2/deep: stateful signature at depth 255, last byte altered; counter 0x0000`) — FND-366617
- `src/test/data/shrincs_vectors.json:1-353` (`44 entries; 24 valid stateful signatures, counters 1 to 207`) — FND-366617
- `src/crypto/shrincs.cpp:295-304` (`wots_c_pubkey_from_sig: ReadBE16 counter L298, Grind L300, digit-sum test L304`) — FND-366617
- `src/test/shrincs_tests.cpp:134-175` (`shrincs_signature_cache: signature constant with counter 0 (L143), accepting call L175`) — FND-366617
- `src/test/shrincs_tests.cpp:24-77` (`reference_vectors: drives shrincs_vectors.json; this revision has no cache test`) — FND-366617
- `test/functional/feature_tapscript_c2.py:351-354` (`the depth-255 attempts; L353 alters the last byte of a fresh signature to make row 11`) — FND-366617
- `bip-tapscript-c2/test-vectors.json:1-202` (`200 rows; 27 valid stateful signatures in passing rows, counters 3 to 281`) — FND-366617

## Suggested fix for FND-366617

Add a passing entry with counter 0 to each file. For the script file, row 11 already supplies one: the same transaction with the last signature byte changed back from 1f to 1e is a valid spend.
