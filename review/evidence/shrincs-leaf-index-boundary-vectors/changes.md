# Changes and sources — Add SHRINCS leaf-index boundary and Merkle-climb vectors across all depths

Add vectors that cover the leaf-index range check and the authentication-path climb at the depths and index widths that are currently untested. They include max-valid, out-of-range, unused-high-bit and right-child-at-high-level cases. Each new negative vector fails only because of the check it targets.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Adds a signature-size test for every leaf depth (1 to 255), which pins the leaf-index byte width at each boundary, and a smoke test that out-of-range leaf indexes are rejected at each partial-byte depth. | [FND-194406](https://shrincs.review/findings/FND-194406/) · [FND-193444](https://shrincs.review/findings/FND-193444/) · [FND-196518](https://shrincs.review/findings/FND-196518/) |