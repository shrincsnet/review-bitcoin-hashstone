# Changes and sources — Strengthen script asset vectors for P2MR push form, 2SWAP/2ROT, and P-521 R parity

Three vector gaps let plausible bugs pass: a generic push parser treating a 35-byte OP_PUSHDATA1 program as P2MR, 2SWAP and 2ROT doing nothing, and an x-only final comparison ignoring R parity. Add rows that discriminate each case.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a test pinning that the 35-byte OP_PUSHDATA1 form of a P2MR output is not a witness program and that spending it with a witness fails with the unexpected-witness error. | [FND-330643](https://shrincs.review/findings/FND-330643/) |