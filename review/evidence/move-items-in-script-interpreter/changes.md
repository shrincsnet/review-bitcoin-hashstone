# Changes and sources — Use std::move for stack items and cached hash results in the script interpreter

The DUP-family opcodes, OP_2ROT, OP_ROLL and OP_IFDUP copy local Item handles with extra atomic refcount operations. The cached OP_RIPEMD160/OP_SHA1/OP_SHA256 hit path copies the hash result twice. The PR adds std::move at those sites with no behavior change.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | Move the decoded push value into the stack rather than copying it; it is overwritten by the next GetOp call anyway. The remaining stack-opcode and cached-hash push sites were not visible and are not changed. | [FND-288379](https://shrincs.review/findings/FND-288379/) · [FND-297885](https://shrincs.review/findings/FND-297885/) |