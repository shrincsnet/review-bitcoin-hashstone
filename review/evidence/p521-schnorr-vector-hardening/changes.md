# Changes and sources — Add P-521 Schnorr vectors that catch missing pk/R validation

Today a verifier that decodes an all-zero pk as infinity, or one that has no reserved-bit check, still passes every CSV and JSON row. Add negative vectors that only a correct verifier rejects.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/p521_schnorr_vectors.json` | Adds two invalid vectors that pair the all-zero public key with crafted (r, s), which a verifier that treats that key as infinity would wrongly accept. | [FND-300085](https://shrincs.review/findings/FND-300085/) |
| `src/test/p521_tests.cpp` | Updates the expected total and 32-byte-message vector counts for the two new rows. | [FND-300085](https://shrincs.review/findings/FND-300085/) |