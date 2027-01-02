# Changes and sources — Add tests for secp521r1 keypair getters with aliased output buffers

No test currently passes an output that overlaps the keypair to secp521r1_keypair_sec or secp521r1_keypair_pub. The existing clear-before-copy ordering is therefore unpinned and could regress unnoticed. The PR adds two aliasing tests, each compared against a copy made beforehand.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/modules/extrakeys/main_impl.h` | Read the keypair before clearing or overwriting the output, so overlapping outputs keep the right bytes, while a NULL keypair still clears the output. | [FND-390416](https://shrincs.review/findings/FND-390416/) |
| `src/test/p521_tests.cpp` | Add a test that calls the secret and public getters with outputs overlapping the keypair and compares against a copy made beforehand. | [FND-390416](https://shrincs.review/findings/FND-390416/) |