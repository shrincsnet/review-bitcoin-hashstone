# Recorded evidence — Add SHRINCS vectors for depth 255 with empty context, leaf-index encodings 5-7 bytes, depths 33-39, and 49-byte keys

Question: Should the SHRINCS unit tests and vectors cover an empty-context depth-255 signature, 5-, 6- and 7-byte leaf indexes, depths 33 to 39, and a valid signature with a 49-byte key?

## FND-307963 — The depth-255 SHRINCS vectors use a 17-byte context and miss the 509-compression case

- Severity: **informational** · Reviews: 2
- Full record: [FND-307963](https://shrincs.review/findings/FND-307963/)

Both valid depth-255 signatures in shrincs_vectors.json use a 17-byte context. This adds one SHA-256 compression to the inner message hash. With a 32-byte message and empty context, the deepest valid example reaches depth 70.

### What is happening

The gap is in Hashstone's shared test vectors. Both valid depth-255 signatures in shrincs_vectors.json have a 32-byte message and a 17-byte context. With an empty context and a 32-byte message, the deepest valid examples reach depth 70.

### Why it matters

An implementer checking the table with either longest signature would count 510 compressions even with the seed midstate ready. The context pushes the inner message hash into a third block. The table's 509 is correct for its stated inputs.

## FND-286770 — shrincs_tests omits 5-, 6-, and 7-byte leaf-index insertions and depths 33 to 39

- Severity: **informational** · Reviews: 3
- Full record: [FND-286770](https://shrincs.review/findings/FND-286770/)

At bitcoin-hashstone/bitcoin b469e9c9, leaf_index_of_four_bytes inserts only 4 zero bytes (+4, 8-byte index) and skips depths below 40. shrincs_vectors.json has zero rows in depths 5-62 (including 33-39), and no test inserts 1, 2, or 3 zero bytes at offset 17 to check 5-, 6-, or 7-byte encodings.

### What is happening

`leaf_index_of_four_bytes` skips `255 - sig[0] < 40` and inserts only four zero bytes at offset 17 (an eight-byte index). `src/test/data/shrincs_vectors.json` contains zero stateful rows (valid or invalid) at depths 5 through 62, omitting 33 through 39. No test inserts one, two, or three zero bytes at offset 17 (five-, six-, or seven-byte indices).

### Why it matters

`shrincs::Verify` is correct and rejects wrong lengths before parsing. This is strictly a test-coverage gap: a verifier keeping `SignatureSize` right while accepting five-, six-, or seven-byte indices in `Verify` — or mis-sizing depths 33 through 39 — passes `leaf_index_of_four_bytes`, `reference_vectors` (trailing +1 and +16 only), and `malformed_input` (no depths 3–62, step 13 above 700 on all-zero buffers).

## FND-302464 — Fuzz target shrincs_verify misses the 49-byte key case with a valid signature

- Severity: **informational** · Reviews: 2
- Full record: [FND-302464](https://shrincs.review/findings/FND-302464/)

shrincs_verify samples 47- and 49-byte keys but never pairs them with a valid signature: its PUBKEY_SIZE assertion sits behind if (valid). Unit tests pair a valid signature with a 47-byte key but not 49 bytes, so the less-than mutant survives.

### What is happening

This concerns a test harness for the C++ verifier, not SHRINCS itself. The fuzz target shrincs_verify at tapscript_c2.cpp, lines 85-108, does generate 47- and 49-byte keys, but only with unstructured remaining bytes as the signature. Its size assertion at line 97 sits inside if (valid), and no valid signature is constructed or seeded, so the assertion never runs. shrincs_tests.cpp line 79 pairs a valid signature with a 47-byte key, but no test does so with 49 bytes.

### Why it matters

Changing the guard at shrincs.cpp line 345 from not-equal to less-than would accept a 49-byte key whose first 48 bytes are valid and ignore the trailing byte, while passing every current test and the fuzz target. The verifier itself is correct, so the gap is test coverage only.
