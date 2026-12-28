# Reproduction — Test SignatureSize for all 256 SHRINCS indicator bytes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `bip-0363.md:461-464` — FND-201828
- `bip-0363.md:3343-3363` — FND-201828
- `src/crypto/shrincs.h:24-41` — FND-201828
- `src/crypto/shrincs.cpp:46-55` — FND-201828
- `src/crypto/shrincs.cpp:335-341` — FND-201828
- `src/crypto/shrincs.cpp:359-361` — FND-201828
- `src/test/shrincs_tests.cpp:24-39` — FND-201828
- `src/test/shrincs_tests.cpp:96-110` — FND-201828
- `src/test/shrincs_tests.cpp:112-126` — FND-201828
- `src/test/data/shrincs_vectors.json:1-354` — FND-201828
- `src/test/pq_script_assets_tests.cpp:75-121` — FND-201828
- `src/test/data/pq_script_assets.json:1-7490` — FND-201828
- `test/functional/feature_tapscript_c2.py:123-124` — FND-201828
- `test/functional/feature_tapscript_c2.py:350-352` — FND-201828
- `test/functional/test_framework/crypto/shrincs.py:127-141` — FND-201828
- `test/functional/test_framework/crypto/shrincs.py:1869-1873` — FND-201828

## Suggested fix for FND-201828

Add a loop over all 256 indicator bytes asserting that SignatureSize lies in 548 to 4615 for indicators 0 to 254, equals 5777 for 255, and matches the BIP 363 field sum. Add valid signatures at unsampled indicators such as 100 and 128 to 184.
