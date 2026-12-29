# Recorded evidence — Add CLTV/CSV and amount-binding vectors for 0xc2 and P2MR leaves

Question: Should the shared script vectors exercise non-zero lock time, sequence and amount, and OP_CHECKLOCKTIMEVERIFY/OP_CHECKSEQUENCEVERIFY inside 0xc2 and P2MR leaves?

## FND-328675 — The shared 0xc2 and P2MR script vectors fix lock time, sequence and version and never run a timelock opcode

- Severity: **informational** · Reviews: 3
- Full record: [FND-328675](https://shrincs.review/findings/FND-328675/)

All 168 rows spend with version 2, lock time 0 and sequence 0 and use two amounts; no leaf runs OP_CHECKLOCKTIMEVERIFY or OP_CHECKSEQUENCEVERIFY although every row enables both. No row isolates a change in lock time, sequence or amount.

### What is happening

All 168 transactions carry the same version, a zero lock time and a zero sequence, and only two spent amounts occur. No leaf script uses the two timelock opcodes, even though every row turns their rules on. So no row shows what happens when the lock time, the sequence or the spent amount changes, and the timelock opcodes are never run inside a new leaf.

### Why it matters

The signature message of the new leaf version commits to the lock time, the sequence and the spent amounts. An implementation that takes one of them from the wrong place, or that handles a timelock opcode wrongly in the new leaf, still passes every row. Since the file is offered as a conformance set, its users get no signal for those fields.
