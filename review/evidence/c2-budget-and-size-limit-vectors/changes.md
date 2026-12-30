# Changes and sources — Add 0xc2 vectors and a test for budget ordering, witness-count size, large keys and numeric limits

Several resource-limit behaviours are not pinned: charging before calling the SHRINCS or P-521 verifier, witness-count serialization at 253 or more elements, unknown keys over 520 bytes, and the 4-byte CScriptNum limit on large items for OP_NOT, OP_0NOTEQUAL, OP_ADD and OP_NUMEQUAL. Add targeted vectors and a recording-checker unit test so these mutations are caught.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a test that builds a single-leaf 0xc2 spend and checks OP_NOT, OP_0NOTEQUAL, OP_ADD and OP_NUMEQUAL accept a 4-byte item but fail on 600-byte and 6000-byte items. | [FND-331659](https://shrincs.review/findings/FND-331659/) |