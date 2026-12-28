# Changes and sources — Add WOTS+C grind-counter and sum-240 vectors and derive the constant sum from the width

Add valid stateful vectors with counters above 255 (and above 511) and invalid vectors whose only defect is a digit sum other than 240. Replace the bare literal 240 with a derived value or a static_assert tied to the chain width.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/shrincs.cpp` | Derives the WOTS+C constant sum from the chain count and chain maximum, and adds compile-time checks that pin it to 240 and tie the hard-coded 4-bit digit split to the chain width and hash size. | [FND-199376](https://shrincs.review/findings/FND-199376/) |