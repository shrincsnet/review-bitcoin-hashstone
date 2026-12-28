# Changes and sources — Run SHRINCS vectors under every available SHA-256 implementation

Add a test that forces the standard, SSE4, SHA-NI and ARMv8 SHA-256 code where available and re-runs the SHRINCS vectors with each, checking that all verdicts agree.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Adds a test case that forces each runnable SHA-256 transform in turn, re-runs the reference vector rows (plus an altered-signature check) under each, and compares verdicts across implementations. The auto-detected selection is restored by a scope guard. | [FND-198939](https://shrincs.review/findings/FND-198939/) |