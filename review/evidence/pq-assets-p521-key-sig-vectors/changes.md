# Changes and sources — Add cross-key-type, zero-half, annex+codeseparator and P2MR malformed-key P-521 vectors

P-521 and SHRINCS handling has gaps in the shared vectors. No row pairs a 48-byte key with a P-521 signature or a 66-byte key with a SHRINCS signature. No row has a zero signature half at zero budget margin. No row combines an annex with an executed OP_CODESEPARATOR. Malformed P-521 keys appear only in P2TR rows.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a test spending a 0xc2 leaf with a 48-byte key and P-521 sized signatures, and a 66-byte key with SHRINCS sized signatures, expecting each scheme's size error. | [FND-269893](https://shrincs.review/findings/FND-269893/) |