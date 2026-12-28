# Changes and sources — Add P2MR 0xc2 vectors for empty-stack spends, annex and exact budget

No P2MR 0xc2 row has an empty initial stack, an annex, an exact budget boundary, or CompactSize-prefix sensitivity. The only coverage for these is on Taproot spends or other leaf versions. Add P2MR-specific rows to the vectors and functional tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Add a valid no-argument P2MR 0xc2 spend and an empty-final-stack spend that fails cleanstack. | [FND-198616](https://shrincs.review/findings/FND-198616/) |
| `test/functional/feature_p2mr.py` | Add two SHRINCS P2MR 0xc2 spends with an annex, one signed over it and one signed as if there were none. | [FND-187427](https://shrincs.review/findings/FND-187427/) |