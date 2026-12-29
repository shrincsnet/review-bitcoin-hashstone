# Recorded evidence — Use std::move for stack items and cached hash results in the script interpreter

Question: Should the stack opcodes and cached large-item hash path move local Item handles into the stack instead of copying them?

## FND-288379 — The nine stack-manipulation opcodes copy their local items into the stack instead of moving them

- Severity: **low** · Reviews: 3
- Full record: [FND-288379](https://shrincs.review/findings/FND-288379/)

Confirmed: the nine named opcodes (plus OP_IFDUP) copy local Item handles into push_back/insert with no std::move. The DUP-family cost is three atomic reference-count operations per pushed element, not doubled increments — the local's release is atomic too; OP_2ROT and OP_ROLL pay more.

### What is happening

This concerns the bitcoin-hashstone fork's script evaluator, not SHRINCS itself. Each copy and local destruction performs an atomic read-modify-write on the shared pointer's count, so each duplicated element costs three atomic operations instead of the one the move-based form needs; OP_2ROT and OP_ROLL additionally pay releases of the erased slots that moving skips. The question's premise is confirmed; its doubling figure counts only the increments.

### Why it matters

No script verdict changes: the copies share the same bytes and memo data, and the move-fixed control yields identical result stacks for all ten opcodes. The cost is extra atomic operations in the 0xc2 execution path, the only path that uses the shared stack item, under scripts of up to 4,000,000 weight units. The fix is concrete: move the locals into the stack.

## FND-297885 — Cached large-item hash hits copy the hash result twice, one copy avoidable

- Severity: **low** · Reviews: 3
- Full record: [FND-297885](https://shrincs.review/findings/FND-297885/)

On a cached OP_RIPEMD160, OP_SHA1 or OP_SHA256 hit over 520 bytes, the evaluator copies the stored hash result twice and allocates one shared data block. Moving the local result into the push removes the second copy and its allocation; results are unchanged.

### What is happening

This implementation detail is in the bitcoin-hashstone script evaluator, not SHRINCS itself. On a cached hit over 520 bytes, the hash helper returns the stored result by value, one 20- or 32-byte copy, and the opcode body passes that local result as an lvalue into the by-value constructor, making a second copy and allocating a shared data block (lines 502, 517-524, 1154-1156). Moving the local into the push would leave only the necessary copy and shared block.

### Why it matters

Every cached base hash opcode on a large item therefore performs one extra 20- or 32-byte heap allocation and free. About 1.33 million such extra allocator calls can fit in a 4,000,000-weight block repeating a large-item hash. No hash value, stack result or validity verdict changes, and the specification's timing figures are not shown to be exceeded.
