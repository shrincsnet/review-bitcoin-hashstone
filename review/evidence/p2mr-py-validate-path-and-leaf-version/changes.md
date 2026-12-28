# Changes and sources — Reject out-of-range paths and leaf versions in the P2MR Python reference

compute_control_block masks the path with path & 1 and path >>= 1, so negative or too-large paths produce a valid control block for a different leaf. leafVersion is never validated, so 256, negative values and True alias silently. The PR adds input validation and negative tests.

| File | Reason | Findings |
| --- | --- | --- |
| `bip-0360/ref-impl/python/p2mr_validation.py` | New helpers that raise ValueError for negative or oversized paths and for leaf versions that are not even integers in 0..254 (booleans rejected). | [FND-187219](https://shrincs.review/findings/FND-187219/) · [FND-190246](https://shrincs.review/findings/FND-190246/) |
| `bip-0360/ref-impl/python/test_p2mr_validation.py` | New unit tests covering path=-1, path=2^depth, leaf version 256, negative versions, odd versions and booleans. | [FND-187219](https://shrincs.review/findings/FND-187219/) · [FND-190246](https://shrincs.review/findings/FND-190246/) |