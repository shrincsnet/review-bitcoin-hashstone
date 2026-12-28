# Changes and sources — Add P-521 library tests for NULL aux signing, tweak aliasing, and SHAKE256 scalar reduction

Three P-521 behaviors are correct on reading but not pinned by any test: the zero-aux fallback in signing, the read-before-clear ordering in tweak_add, and the SHAKE256 expansion and reduction. This PR adds direct tests against known vectors and the Python reference.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Adds a test that signs with a NULL aux and with an explicit zero aux and compares both to row 1 of the shared vector file, so the NULL fallback is pinned to a known signature. | [FND-196760](https://shrincs.review/findings/FND-196760/) |
| `src/test/p521_tests.cpp` | Adds a tweak_add test with the tweak pointing into the public key's own bytes, compared against a disjoint call, plus a cancelling tweak that must fail and leave the key bytes zero. | [FND-197920](https://shrincs.review/findings/FND-197920/) |