# Changes and sources — Reject non-byte memoryviews in P-521 Python reference code

len() counts memoryview elements while concatenation and int.from_bytes consume all bytes, so wide or 2D views bypass the 66/32-byte checks and misframe the SHAKE256 transcripts. This PR normalizes accepted inputs to bytes and rejects other views in both copies of the reference code.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p521.py` | Added a helper that converts accepted byte inputs to bytes and rejects wide or multi-dimensional memoryviews, and called it in every function that measures length, frames hash input or decodes integers. | [FND-299767](https://shrincs.review/findings/FND-299767/) |
| `test/functional/p521_input_validation_tests.py` | New tests showing wide-item and two-dimensional views are rejected while one-dimensional byte views still work. | [FND-299767](https://shrincs.review/findings/FND-299767/) |