# Reproduction — Add missing SHRINCS Verify cases: width-transition indicators, final auth node, checksum extremes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/test/shrincs_tests.cpp:96-110` (`signature_size: eight width-transition indicators through SignatureSize only`) — FND-187235
- `src/test/shrincs_tests.cpp:112-126` (`malformed_input: indicator list L117 and size sweep L118`) — FND-187235
- `src/test/shrincs_tests.cpp:41-49` (`reference_vectors: sampled bit-flip loop on valid rows`) — FND-187235
- `src/crypto/shrincs.cpp:335-340` (`SignatureSize with FXMSS_INDEX_BITS 32`) — FND-187235
- `src/crypto/shrincs.cpp:343-371` (`Verify: exact-size check, index width, big-endian parse, range gate`) — FND-187235
- `src/crypto/shrincs.h:24-41` (`signature size constants and SignatureSize declaration`) — FND-187235
- `src/test/data/shrincs_vectors.json:1-353` (`44 rows; indicator byte census`) — FND-187235
- `src/test/shrincs_tests.cpp:41-61` — FND-194034
- `src/test/shrincs_tests.cpp:47-67` — FND-194034
- `src/test/shrincs_tests.cpp:134-188` — FND-194034
- `src/crypto/shrincs.cpp:28-44` — FND-194034
- `src/crypto/shrincs.h:27-38` — FND-194034
- `src/test/data/shrincs_vectors.json:264-324` — FND-194034
- `src/test/data/shrincs_vectors.json:348-356` — FND-194034
- `src/test/data/pq_script_assets.json:235-265` — FND-194034
- `src/test/data/pq_script_assets.json:845-860` — FND-194034
- `src/test/data/pq_script_assets.json:3129-3140` — FND-194034
- `src/test/pq_script_assets_tests.cpp:49-124` — FND-194034
- `test/functional/feature_tapscript_c2.py:339-402` — FND-194034
- `test/functional/feature_tapscript_c2.py:415-435` — FND-194034
- `test/functional/feature_p2mr.py:294-325` — FND-194034
- `src/test/shrincs_tests.cpp:41-49` — FND-202588
- `src/test/shrincs_tests.cpp:24-77` — FND-202588
- `src/test/data/shrincs_vectors.json:1-353` — FND-202588
- `src/crypto/shrincs.cpp:174-200` — FND-202588
- `src/crypto/shrincs.cpp:24-35` — FND-202588
- `bip-0363.md:1403-1448` — FND-202588

## Suggested fix for FND-187235

Add 0xde, 0xdf, 0xe6, 0xe7, 0xee, 0xef, 0xf6 and 0xf7 to L117, plus a
vector row or explicit `Verify` call at one of them.

## Suggested fix for FND-194034

Append fixed positions to the stateless loop - one byte in each of the three checksum ranges, one byte inside 5761-5776 - or add a data-file row that alters the top layer's final node, mirroring the stateful final-byte row.

## Suggested fix for FND-202588

Add stateless vectors whose message nibbles are all 0 and all 15, giving checksums 480 and 0, and sample a byte of chain 34 in each layer.
