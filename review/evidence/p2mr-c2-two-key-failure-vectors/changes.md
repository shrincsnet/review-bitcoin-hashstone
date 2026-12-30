# Changes and sources — Add failure vectors for two-key P2MR 0xc2 leaves

The three two-key P2MR 0xc2 leaves are positive-only in both the vector file and the functional test. Add failure cases for swapped signature order, an empty second signature, and an invalid non-empty second signature.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Add empty, invalid, wrong-key-version and (for P-521 pairs) swapped signature failures for the two-key 0xc2 leaves shrincs2, p521leaf and p521nofn, and fund enough outputs for them. | [FND-342214](https://shrincs.review/findings/FND-342214/) |