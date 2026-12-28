# Changes and sources — Add SHRINCS length, parameter-bound and mixed-charge vectors

The vectors never exercise the 5,777/5,778-byte stateful-indicator lengths, the 64-bit-width lengths at depths 33-255, the leaf-index, digit-sum and counter bounds, or a leaf mixing stateful and stateless checks. An implementation can get any of these wrong and still pass. Add negative and boundary rows to the vector files and tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/shrincs_vectors.json` | Adds a rejected vector with a non-255 first byte on an oversized item, a partial step toward the 5,777/5,778-byte rows. | [FND-195500](https://shrincs.review/findings/FND-195500/) |