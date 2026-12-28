# Changes and sources — Add a benchmark for repeated OP_EQUALVERIFY on distinct 6,000-byte items

The existing 0xc2 benchmark has no equality opcode, so the two-script-bytes-per-comparison worst case is untimed. This PR adds a benchmark using equal but separately stored 6,000-byte witness items and a script repeating OP_2DUP OP_EQUALVERIFY up to the block weight limit, reporting validation time and bytes compared.

| File | Reason | Findings |
| --- | --- | --- |
| `src/bench/verify_script.cpp` | Add a benchmark that repeats OP_2DUP OP_EQUALVERIFY on two distinct equal 6,000-byte items in a 0xc2 leaf up to the block weight limit and reports time per byte compared. | [FND-193148](https://shrincs.review/findings/FND-193148/) |