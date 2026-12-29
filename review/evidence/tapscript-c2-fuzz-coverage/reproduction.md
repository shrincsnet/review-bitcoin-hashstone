# Reproduction — Strengthen tapscript_c2 fuzz targets with mutation checks, deep-stack comparison, and annex witnesses

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/fuzz/tapscript_c2.cpp`

## Cited source locations

- `src/test/fuzz/tapscript_c2.cpp:126-181` — FND-302424
- `src/test/fuzz/tapscript_c2.cpp:169-180` — FND-302424
- `src/script/interpreter.cpp:1333-1335` — FND-302424
- `src/script/interpreter.cpp:2052-2065` — FND-302424
- `src/script/script.h:49-49` — FND-302424
- `src/test/large_stack_item_tests.cpp:96-116` — FND-302424
- `src/test/large_stack_item_tests.cpp:162-206` — FND-302424
- `test/functional/feature_tapscript_c2.py:265-325` — FND-302424
- `test/functional/feature_tapscript_c2.py:455-468` — FND-302424
- `src/test/fuzz/tapscript_c2.cpp:85-108` — FND-302462
- `src/test/shrincs_tests.cpp:47-68` — FND-302462
- `src/test/data/shrincs_vectors.json:1-354` — FND-302462
- `src/crypto/shrincs.cpp:264-292` — FND-302462
- `src/crypto/shrincs.cpp:343-386` — FND-302462
- `test/functional/feature_tapscript_c2.py:335-357` — FND-302462
- `bip-0363.md:3312-3316` — FND-302462
- `bip-0363.md:3338-3341` — FND-302462
- `bip-0363.md:3369-3376` — FND-302462
- `src/test/fuzz/tapscript_c2.cpp:49-67` — FND-302747
- `src/test/fuzz/tapscript_c2.cpp:126-180` — FND-302747
- `src/script/interpreter.cpp:2133-2148` — FND-302747
- `src/script/interpreter.cpp:2150-2252` — FND-302747
- `src/script/script.h:735-739` — FND-302747
- `bip-tapscript-c2.md:100-103` — FND-302747
- `bip-tapscript-c2.md:242-252` — FND-302747
- `test/functional/feature_p521_tapscript.py:304-309` — FND-302747
- `test/functional/feature_p2mr.py:203-209` — FND-302747
- `test/functional/feature_p2mr.py:294-350` — FND-302747
- `src/test/data/pq_script_assets.json:7350-7375` — FND-302747
- `bip-tapscript-c2/test-vectors.json:138-139` — FND-302747
- `src/test/fuzz/tapscript_c2.cpp:126-181` — FND-302699
- `src/script/interpreter.cpp:368-397` — FND-302699
- `src/script/script.h:66-91` — FND-302699
- `src/test/tapscript_c2_tests.cpp:148-211` — FND-302699
- `bip-tapscript-c2.md:150-201` — FND-302699
- `bip-tapscript-c2/test-vectors.json:192-198` — FND-302699

## Suggested fix for FND-302424

Compare item sizes, hashes, and order above 100 items where the check fits within the combined limit, and add deterministic deep-stack cases covering 101 to 1000 items.

## Suggested fix for FND-302462

Add a known-valid signature to the target, assert shrincs::Verify accepts it, then assert rejection for copies with each single-bit flip in R, the counter, WOTS chains, FORS paths and authentication paths, and for truncated or extended copies; or seed the target from a valid vector.

## Suggested fix for FND-302747

Append a fuzzer-chosen annex beginning with 0x50 in MakeWitness, compute the reference budget from that same witness, and add a P2MR 0xc2 annex pair at budget zero and minus one to the functional tests.

## Suggested fix for FND-302699

Add a test script checking a 32-, 48- (both indicators) and 66-byte key in one leaf at the exact summed charge (411 stateful, 1001 stateless) and one less, asserting success and SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT, and seed the shared-stack fuzzer.
