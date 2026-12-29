# Reproduction — Add SHRINCS vectors for depth 255 with empty context, leaf-index encodings 5-7 bytes, depths 33-39, and 49-byte keys

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/test/data/shrincs_vectors.json:1-354` — FND-307963
- `src/test/shrincs_tests.cpp:20-126` — FND-307963
- `bip-0363.md:104-118` — FND-307963
- `bip-0363.md:1225-1238` — FND-307963
- `bip-0363.md:3343-3376` — FND-307963
- `src/crypto/shrincs.cpp:112-125` — FND-307963
- `src/crypto/shrincs.cpp:256-260` — FND-307963
- `src/crypto/shrincs.cpp:343-386` — FND-307963
- `src/test/shrincs_tests.cpp:61-68` (`reference_vectors`) — FND-286770
- `src/test/shrincs_tests.cpp:85-132` (`leaf_index_of_four_bytes, signature_size, malformed_input`) — FND-286770
- `src/test/data/shrincs_vectors.json:1-354` (`shrincs_vectors`) — FND-286770
- `src/crypto/shrincs.cpp:335-387` (`SignatureSize, Verify`) — FND-286770
- `src/test/fuzz/tapscript_c2.cpp:85-108` — FND-302464
- `src/test/fuzz/tapscript_c2.cpp:89` — FND-302464
- `src/crypto/shrincs.cpp:343-349` — FND-302464
- `src/crypto/shrincs.h:24-25` — FND-302464
- `src/crypto/shrincs.h:43-56` — FND-302464
- `src/test/shrincs_tests.cpp:34-79` — FND-302464
- `src/test/data/shrincs_vectors.json:1-354` — FND-302464
- `src/test/tapscript_c2_tests.cpp:150-169` — FND-302464
- `src/script/interpreter.cpp:378-421` — FND-302464
- `src/script/interpreter.cpp:1823-1828` — FND-302464
- `bip-0363.md:3320-3331` — FND-302464
- `bip-0363/impl/shrincs.py:1918-1926` — FND-302464

## Suggested fix for FND-307963

Add a valid depth-255 signature for a 32-byte message and an empty context. Keep the two existing examples. The context is signed, so the new example needs its own signature.

## Suggested fix for FND-286770

Loop `leaf_index_of_four_bytes` over `{1, 2, 3, 4}` zero bytes at offset 17, lower the filter from `40` to `33`, and add a valid stateful vector in depths 33 through 39.

## Suggested fix for FND-302464

Add a negative check beside shrincs_tests.cpp line 79 that calls shrincs::Verify with a valid signature and the 48-byte key extended to 49 bytes, expecting false.
