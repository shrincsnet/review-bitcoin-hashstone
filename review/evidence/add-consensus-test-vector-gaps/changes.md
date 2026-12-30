# Changes and sources — Add missing P2MR root-check and 0xc2 OP_IF/OP_NOTIF test vectors

Two consensus-relevant checks have no tests that would fail if they were weakened. Comparing only 31 of 32 bytes of the P2MR root passes all current tests, and rejecting 0x01 as an OP_IF argument in 0xc2 passes every pinned vector. Adding a few vector rows and functional-test cases closes both gaps without changing code behavior.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Spends the 0xc4 leaf from outputs whose program differs from the Merkle root in byte 0, 16 or 31, so comparing fewer than 32 bytes would be caught. | [FND-336873](https://shrincs.review/findings/FND-336873/) |
| `test/functional/feature_tapscript_c2.py` | Adds 0xc2 leaves that run OP_IF and OP_NOTIF with 0x01, an empty argument and 0x02, covering both branches and the minimal-argument failure. | [FND-337086](https://shrincs.review/findings/FND-337086/) |