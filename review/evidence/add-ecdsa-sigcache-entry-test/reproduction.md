# Reproduction — Add unit test for ECDSA signature-cache entry inputs

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`

## Cited source locations

- `src/script/sigcache.h:42-43` — FND-338436
- `src/script/sigcache.cpp:48-52` — FND-338436
- `src/script/sigcache.cpp:90-100` — FND-338436
- `src/validation.cpp:2017-2024` — FND-338436
- `src/validation.cpp:2663-2675` — FND-338436
- `src/test/p521_tests.cpp:142-156` — FND-338436
- `src/test/shrincs_tests.cpp:173-188` — FND-338436
- `src/test/pq_script_assets_tests.cpp:61` — FND-338436
- `src/test/transaction_tests.cpp:544-548` — FND-338436

## Suggested fix for FND-338436

Add a unit test beside the P-521 and SHRINCS cache cases that computes ECDSA entries for one valid sighash, public key and signature, then changes each separately and asserts the entry differs. Also store a valid entry with a storing checker and assert a reading checker rejects a changed signature, key and sighash.
