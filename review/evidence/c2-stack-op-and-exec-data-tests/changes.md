# Changes and sources — Add deterministic OP_PICK/OP_ROLL error cases and ScriptExecutionData comparison to large-stack tests

The tests use OP_PICK/OP_ROLL only with index 1, and the differential test checks only ScriptError and the final stack. Add deterministic invalid-index cases and compare all execution-data fields after success and failure.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/large_stack_item_tests.cpp` | Added a deterministic case that gives OP_PICK and OP_ROLL a negative, an out-of-range and a five-byte index in a 0xc2 leaf, and pins the expected errors against the vector-based reference run. | [FND-193282](https://shrincs.review/findings/FND-193282/) |