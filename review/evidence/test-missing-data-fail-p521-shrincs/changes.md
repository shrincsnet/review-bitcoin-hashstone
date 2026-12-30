# Changes and sources — Add unit test for MissingDataBehavior::FAIL in P-521 and SHRINCS signature checks

No test builds a checker with MissingDataBehavior::FAIL and calls these two checks, so a flipped return would treat missing txdata as a valid signature without any test failing. Add a unit test that asserts both return false.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/script_tests.cpp` | Add a test showing CheckP521Signature and CheckShrincsSignature return false when transaction data is missing and the behavior is FAIL. | [FND-337076](https://shrincs.review/findings/FND-337076/) |