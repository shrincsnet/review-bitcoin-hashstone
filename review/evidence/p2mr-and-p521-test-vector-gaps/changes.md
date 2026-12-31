# Changes and sources — Add missing P521 key-length and P2MR control block / code separator test coverage

Three independent coverage gaps let regressions pass unnoticed: dropping the 66-byte key length guard in P521Verify, skipping the Merkle root check when the P2MR control block path is empty, and failing to commit to the code separator position in P2MR. This PR adds targeted unit tests, functional tests, and regenerated vectors to cover all three.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Adds a 133-byte 0x04-prefixed key case next to the 67-byte compressed one, checking P521Verify rejects it by length. | [FND-330658](https://shrincs.review/findings/FND-330658/) |
| `test/functional/feature_p2mr.py` | Adds a failure case spending the depth-1 secp leaf with a 1-byte control block, expecting a witness program hash mismatch, and funds one more output for it. | [FND-356372](https://shrincs.review/findings/FND-356372/) |