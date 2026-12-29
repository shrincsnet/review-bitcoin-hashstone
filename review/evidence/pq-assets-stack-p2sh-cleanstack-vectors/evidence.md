# Recorded evidence — Add stack, cleanstack and P2SH-wrapped witness v2 vectors to pq_script_assets

Question: Should pq_script_assets.json include vectors for 0xc2 cleanstack failure, exact stack-size boundaries, stack opcodes on 6,000-byte elements, and P2SH-wrapped witness v2 spends?

## FND-285349 — pq_script_assets.json has no leaf 0xc2 cleanstack failure vector

- Severity: **informational** · Reviews: 3
- Full record: [FND-285349](https://shrincs.review/findings/FND-285349/)

The only cleanstack row in the 168-row pq_script_assets.json is row 114, a P2MR leaf-0xc0 spend leaving 999 items. None of the 136 leaf-0xc2 rows (125 P2TR, 11 P2MR) leaves two items or expects cleanstack, so a verifier that skips the exactly-one check for leaf 0xc2 passes every row.

### What is happening

src/test/data/pq_script_assets.json has 168 rows and one row expecting that error, row 114 (lines 5381-6399). It is a P2MR spend of a leaf version 0xc0 script with 999 initial stack items and a valid signature, leaving 999 items. None of the 136 leaf version 0xc2 rows (125 Taproot, 11 P2MR) leaves more than one item or expects the cleanstack error; the four P2MR leaf 0xc2 failures fail earlier, and the seven successes end with one item.

### Why it matters

A verifier that omits the exactly-one-item check for leaf version 0xc2, while keeping it for leaf version 0xc0, passes every one of the 168 rows. The shared vector corpus therefore leaves a specified rule for the new leaf version untested and cannot distinguish such a verifier from a conforming one. This is a coverage gap; the interpreter in the same source tree enforces the rule correctly.

## FND-291798 — The 1001-element rows in pq_script_assets.json give the same error with either stack size check removed

- Severity: **informational** · Reviews: 3
- Full record: [FND-291798](https://shrincs.review/findings/FND-291798/)

The two rows named for 1001 initial elements fail with "Stack size limit exceeded" whether that limit is checked on the initial stack or only after each opcode. No row in the file tells the two checks apart. The 999-element row does run, and fails only the exactly-one-item rule.

### What is happening

This concerns the test data of the Hashstone branch of Bitcoin Core, not SHRINCS itself. Neither row shows that the initial stack is checked. Without that check, each script pushes an item and exceeds 1000 anyway, so the later check returns the same error. Conversely, without the later check, the initial check still rejects both rows. No row in the file separates the two.

### Why it matters

The interpreter performs both checks, so nothing is wrong on this branch today. The file is shared with a second implementation, rbitcoin. An implementation missing one of the two checks would still match every row, yet could disagree with Bitcoin Core about which spends are valid.

## FND-279620 — No pq_script_assets.json entry runs a stack opcode besides OP_DUP and OP_DROP on an element over 600 bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-279620](https://shrincs.review/findings/FND-279620/)

Entries 50 to 64 each run a stack opcode, OP_DUP included, on one 600-byte element, and OP_2DROP never meets more. Only OP_DUP, OP_DROP, OP_EQUAL and OP_SIZE ever meet 6,000 bytes.

### What is happening

This is about a test vector file of the node, not the signature scheme. The sixteen stack opcodes that copy, move or remove an element (all but OP_DUP and OP_DROP) never meet an element larger than 600 bytes, although a script in leaf version 0xc2 accepts elements up to 6,000 bytes (src/script/script.h, lines 34 and 88). An implementation that fails one of those opcodes on an element of 601 to 6,000 bytes passes all 168 entries.

### Why it matters

The file exists for other implementations: contrib/hashstone-vectors/native.py (lines 157-210) replays its entries in Core and in rbitcoin. A second implementation with a size limit inside one of those opcodes would agree on every entry and still reject a valid 6,000-byte spend.

## FND-286646 — Shared pq_script_assets.json vectors lack any P2SH-wrapped witness v2 spend

- Severity: **informational** · Reviews: 3
- Full record: [FND-286646](https://shrincs.review/findings/FND-286646/)

0 of 168 vectors in src/test/data/pq_script_assets.json have a non-empty scriptSig or a 17a914 P2SH prevout. Implementations that omit !is_p2sh on witness v2 in VerifyWitnessProgram would cause a consensus split uncaught by the shared vectors.

### What is happening

None of the 168 vectors in src/test/data/pq_script_assets.json test a P2SH-wrapped witness version 2 spend. Every vector has an empty input scriptSig and zero P2SH prevouts (no 17a914 scriptPubKey outputs).

### Why it matters

If an implementation omits the check that is_p2sh is false on witness version 2, it would wrongly reject P2SH-wrapped witness version 2 spends as malformed P2MR spends instead of treating them as upgradable witness programs. That creates a consensus split that src/test/data/pq_script_assets.json would not catch.
