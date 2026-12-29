# Changes and sources — Document and assert an even leaf_version in ComputeTapleafHash

ComputeTapleafHash hashes leaf_version verbatim. Current callers already mask the control byte, but a direct caller passing an odd P2MR control byte would get a mismatched hash. Add a header note and an assertion.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.h` | Documents that ComputeTapleafHash requires an even leaf version and that control bytes must be masked first. | [FND-330327](https://shrincs.review/findings/FND-330327/) |
| `src/script/interpreter.cpp` | Asserts the leaf version is even so an unmasked odd control byte can no longer produce a mismatched leaf hash. | [FND-330327](https://shrincs.review/findings/FND-330327/) |