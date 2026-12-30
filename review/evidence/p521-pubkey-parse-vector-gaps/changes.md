# Changes and sources — Add P-521 bad-key vectors for mod-p aliasing and x = p parsing

Current bad-key rows are signed by the signer's own key, so a parser that reduces mod p or skips the curve check still passes. Add an aliasing vector signed by the original key, a Schnorr vector row, and direct parse assertions for x = p in both encodings.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/p521_schnorr_vectors.json` | Adds an invalid row whose key is x-1 with a reserved bit set, signed by x's key, so a parser that folds the bit into x mod p would wrongly accept it. | [FND-340943](https://shrincs.review/findings/FND-340943/) |
| `src/test/p521_tests.cpp` | Updates the vector row counts and adds direct parse-rejection checks for x = p (both prefixes) and for the aliased key. | [FND-340943](https://shrincs.review/findings/FND-340943/) · [FND-341490](https://shrincs.review/findings/FND-341490/) |