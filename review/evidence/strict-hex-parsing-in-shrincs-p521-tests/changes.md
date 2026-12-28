# Changes and sources — Make SHRINCS and P-521 unit tests reject malformed hex in vector files

Replace ParseHex in the SHRINCS and P-521 unit tests with TryParseHex and assert that decoding succeeded. This prevents a typo in a vector row from silently turning the row into an empty-input rejection test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Added a VectorHex helper built on TryParseHex that requires a value, and used it for every pubkey, msg, ctx and sig field read from the vector file in reference_vectors, leaf_index_of_four_bytes and signature_size. | [FND-196025](https://shrincs.review/findings/FND-196025/) |
| `src/test/p521_tests.cpp` | Added the same strict VectorHex helper and used it in ReadVectors for pubkey, msg and sig, which feeds every P-521 test case. | [FND-196025](https://shrincs.review/findings/FND-196025/) |