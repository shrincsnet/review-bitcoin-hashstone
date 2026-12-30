# Changes and sources — Add unit test for ECDSA signature-cache entry inputs

No pinned test calls ComputeEntryECDSA or varies each input separately, so dropping the sighash or public key from the entry hash goes unnoticed. A new unit test should mirror the existing P-521 and SHRINCS cache tests and check that changing any single field changes the entry and causes a cache miss.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Adds an ECDSA signature-cache test that varies sighash, public key and signature separately and checks both the entry values and cache misses, and includes key.h and pubkey.h for it. | [FND-338436](https://shrincs.review/findings/FND-338436/) |