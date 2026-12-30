# Changes and sources — Add missing test vectors for tapscript budget, sigcache entry and P2MR annex ordering

Three test-only gaps leave behavior unpinned. The 0xc2 corpus never mixes OP_CHECKSIGVERIFY and OP_CHECKSIGADD in one leaf. No unit test checks that the Schnorr cache entry changes with sighash, key or signature. No vector gives a one-element P2MR witness starting with 0x50, so the annex-strip versus witness-count order is unpinned. Adding the tests and vectors closes these gaps without changing consensus code.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Adds a unit test that varies the sighash, x-only key and signature of a Schnorr cache entry and requires each change to alter the entry and miss in the cache. | [FND-338450](https://shrincs.review/findings/FND-338450/) |
| `test/functional/feature_p2mr.py` | Adds a short-witness case with the single element 0x50 (expecting a program hash mismatch) and funds one more output for it. | [FND-352117](https://shrincs.review/findings/FND-352117/) |