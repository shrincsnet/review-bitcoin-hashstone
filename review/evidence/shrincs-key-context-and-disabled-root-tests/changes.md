# Changes and sources — Add SHRINCS tests for zero-root keys, 49-byte keys and over-long contexts

Add vectors and unit tests for keys with a zero sf_root or sl_root, a 49-byte key, and a 256-byte context that is refused only by the context-length check. These cases are currently either missing or masked by other rejection reasons.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | For every valid reference vector, also verify with a 49-byte key (valid key plus one byte) and with the three 16-byte key components rotated, and require both to fail. | [FND-193349](https://shrincs.review/findings/FND-193349/) |