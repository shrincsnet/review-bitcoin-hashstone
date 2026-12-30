# Recorded evidence — Add 0xc2 vectors and a test for budget ordering, witness-count size, large keys and numeric limits

Question: Should the 0xc2 test suite pin the budget-charge ordering, the 3-byte witness count, unknown keys over 520 bytes, and numeric opcode limits on oversized items?

## FND-335528 — No pinned test, nor the row proposed for it, notices a 0xc2 SHRINCS or P-521 verifier run before its charge

- Severity: **informational** · Reviews: 2
- Full record: [FND-335528](https://shrincs.review/findings/FND-335528/)

At hashstone-rest b469e9c9 a 0xc2 check is charged before its SHRINCS or P-521 verifier runs. Charging after the call, whatever it returns, passes every pinned test and the row FND-287332 proposes; only a test recording the budget each verifier is called with notices.

### What is happening

No test checks that order. If the node verified first and took the cost afterwards whatever the
verification said, the same spends would pass and fail with the same errors, so every pinned test
passes, and so does the test already proposed for this gap. (Taking the cost only after a successful
verification changes an error, and some tests notice that.)

### Why it matters

Not for validity: both orders accept and reject the same spends. The cost exists to keep verification
within what the witness pays for; the swapped order does at most one extra verification, only in a
script that runs out of budget, and no test shows it.

## FND-331693 — pq_script_assets.json never pairs a 3-byte witness count with an executed success

- Severity: **informational** · Reviews: 2
- Full record: [FND-331693](https://shrincs.review/findings/FND-331693/)

No succeeding row executes with 253+ witness elements: row 113 (1003 elements, leaf 0xc4) returns before GetSerializeSize; other successes have at most 9. Rows 77, 112, 114 reach GetSerializeSize with 1003/1003/1001 elements but fail on stack size or cleanstack; a one-byte count passes all 168 rows.

### What is happening

This concerns src/test/data/pq_script_assets.json. Of its 168 rows, the only succeeding row with 253 or more witness elements is row 113 (1,003 elements, leaf version 0xc4); src/script/interpreter.cpp, lines 2140-2144, returns success before line 2145, so it computes no budget. Other succeeding rows have at most 9 elements, a one-byte count. Rows 77, 112 and 114 (1,003, 1,003 and 1,001 elements) reach line 2145 but fail the 1,000-item stack limit or the one-item rule independently of the two-byte difference. A verifier encoding the count in one byte at 253 or more elements passes all 168 rows.

### Why it matters

An implementation using this file as its conformance corpus gets no accepting spend that distinguishes the three-byte count. Its validation weight is two units low whenever a witness has 253 or more elements, so a valid spend with one or two units left is rejected.

## FND-335808 — No pq_script_assets row passes an unknown key over 520 bytes to OP_CHECKSIG or OP_CHECKSIGADD in leaf 0xc2

- Severity: **informational** · Reviews: 4
- Full record: [FND-335808](https://shrincs.review/findings/FND-335808/)

All 168 rows decoded: unknown-type keys in leaf 0xc2 are 49 bytes (rows 26-29); no 521-6000 byte unknown key reaches checksig, so a 520-byte cap in EvalChecksigTapscript would pass every row.

### What is happening

Decoding all 168 rows shows the unknown-type keys passed to the signature
check opcodes are only 49 bytes. No row passes an unknown key of 521 to
6000 bytes, so a size cap at the legacy 520-byte limit in the verifier
would pass every row while breaking forward compatibility.

### Why it matters

Yes, modestly: the upgradable-key path above 520 bytes is exactly what a
future key type would need, and the shared fixture does not pin it. The
pinned verifier itself is correct today.

## FND-331659 — No pq_script_assets.json entry tests a >520-byte element on OP_NOT, OP_0NOTEQUAL, OP_ADD, or OP_NUMEQUAL

- Severity: **informational** · Reviews: 2
- Full record: [FND-331659](https://shrincs.review/findings/FND-331659/)

Across all 168 entries of pq_script_assets.json, only OP_NOT (13 rows) and OP_NUMEQUAL (12 rows) appear among numeric opcodes, always on 0- or 1-byte OP_CHECKSIG/OP_CHECKSIGADD results. OP_0NOTEQUAL and OP_ADD never appear, leaving the 4-byte CScriptNum limit untested on >520-byte 0xc2 items.

### What is happening

This finding concerns the Hashstone shared script vector file `src/test/data/pq_script_assets.json`, not the SHRINCS signature scheme itself. Across all 168 entries, no vector passes an element larger than 520 bytes (or larger than 4 bytes) to any numeric opcode. `OP_0NOTEQUAL` and `OP_ADD` never appear in any leaf script. `OP_NOT` (13 entries) and `OP_NUMEQUAL` (12 entries) appear only after `OP_CHECKSIG` or `OP_CHECKSIGADD`, where their inputs are 0-byte or 1-byte results.

### Why it matters

Informational. The reference interpreter enforces the 4-byte limit, so no defect is claimed in the reference node. However, an implementation that relaxes numeric operand size limits alongside the 6,000-byte stack limit—or implements `OP_NOT` with boolean truthiness instead of 4-byte `CScriptNum`—passes all 168 shared vectors while diverging from consensus.
