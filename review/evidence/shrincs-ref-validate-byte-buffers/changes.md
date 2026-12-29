# Changes and sources — Validate byte-buffer parameters at entry in the SHRINCS Python reference

In shrincs.py, len(ctx) and sf_structure unpacking count memoryview items while concatenation copies all bytes. As a result, non-byte contexts are misframed and multi-byte views produce oversized secret keys. The PR validates buffers at function entry.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/crypto/shrincs.py` | Adds as_byte_string(), which normalizes byte buffers and rejects multi-byte or multi-dimensional memoryviews so item counts and byte counts cannot disagree. | [FND-300114](https://shrincs.review/findings/FND-300114/) |