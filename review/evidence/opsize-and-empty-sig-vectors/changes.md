# Changes and sources — Add OP_SIZE sign-pad vectors and empty-signature 0xc0 vectors for 48- and 66-byte keys

OP_SIZE is run only on 600- and 6,000-byte items, so a mutant that drops the 0x00 sign pad on 128..255-byte items passes every row. No row spends an empty signature with a 48- or 66-byte key in leaf 0xc0. Add vectors for both.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds direct tests for OP_SIZE on items of 0, 127, 128, 255, 256, 520 and 521 bytes, including the 0x80 0x00 sign pad, and for empty signatures with 48- and 66-byte keys under the 0xc2 leaf rules. | [FND-342572](https://shrincs.review/findings/FND-342572/) · [FND-342937](https://shrincs.review/findings/FND-342937/) |