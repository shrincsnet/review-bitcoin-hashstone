# Recorded evidence — Add P2MR vectors for control-bit checks on 0xc2, deep paths under 0xc2/0xc4, and pre-activation acceptance

Question: Should the P2MR vectors cover the parity-bit rule with control byte 0xc2, 128/129-node paths under leaf versions 0xc2 and 0xc4, and acceptance of malformed spends when P2MR rules are off?

## FND-186517 — PQ script vector test never checks that malformed P2MR spends still pass before activation

- Severity: **informational** · Reviews: 3
- Full record: [FND-186517](https://shrincs.review/findings/FND-186517/)

The shared P2MR and leaf 0xc2 vector test runs its 79 failure entries only with their required rules on. One P2MR spend is listed with P2MR off, and it is well formed, so a verifier that applied P2MR's structure checks before activation would pass the file.

### What is happening

This concerns a Bitcoin script test, not SHRINCS itself. The test does not take a failing example, switch off the rules it lists, and check that the spend is then accepted. A few separate examples cover that state. Only one of them spends a pay-to-Merkle-root output, and its witness is well formed. Nine failing examples have a malformed witness, such as an empty one or a control block of the wrong size. No example shows that these are accepted before activation.

### Why it matters

Slightly. The node's own code is correct today. But an implementation that applied the structure checks too early would pass the whole file. If a block before activation held such a spend, it would reject a block that other nodes accept.

## FND-187369 — pq_script_assets.json tests the P2MR control-bit error only on a 0xc0 leaf, never with control byte 0xc2

- Severity: **informational** · Reviews: 3
- Full record: [FND-187369](https://shrincs.review/findings/FND-187369/)

In pq_script_assets.json the only row expecting the P2MR control-bit error is row 90, control byte 0xc0 on a 0xc0 leaf. No P2MR row has control byte 0xc2, so an implementation that enforces the bit only when control[0] is 0xc0 passes every row, yet accepts 0xc2-leaf spends that BIP 360 rejects.

### What is happening

This finding is about the hashstone Bitcoin test data, not SHRINCS itself. The
control block starting 0xc2 at line 18 belongs to a P2TR spend, where bit 0 is
the parity bit. Of the 36 P2MR rows, only row 90 expects the control-bit
error, with control byte 0xc0 on a 0xc0 leaf: the valid row 86 with bit 0
cleared. No P2MR row has control byte 0xc2, so the 0xc2 versus 0xc3 pair is
missing. The consumer test only replays these rows.

### Why it matters

An implementation that rejects a cleared bit only when the control byte is
0xc0 passes every row. It would still accept a P2MR spend of a 0xc2 leaf with
control byte 0xc2, which BIP 360 rejects, because clearing bit 0 leaves the
Merkle root unchanged. The shipped code is correct; this is a test coverage
gap.

## FND-192083 — pq_script_assets.json has no 128-node or 129-node P2MR control block under leaf version 0xc2 or 0xc4

- Severity: **informational** · Reviews: 3
- Full record: [FND-192083](https://shrincs.review/findings/FND-192083/)

pq_script_assets.json tests the 128-node limit of a P2MR control block only under leaf version 0xc0 (rows 115-116). The deepest path under 0xc2 or 0xc4 has two nodes and no row there has a control block of an invalid size, so an implementation that checks size per leaf version passes the file.

### What is happening

This is about the Hashstone Bitcoin test data, not about SHRINCS itself. A 128-node Merkle path is accepted and a 129-node path refused (feature_p2mr.py, lines 237-242), both under leaf version 0xc0. Under 0xc2 and 0xc4 the longest path in any row has two nodes, and no row has an invalid control block size. An implementation that reads the leaf version first and lets an unknown version pass, or that uses another depth limit for 0xc2 or 0xc4, would pass every row.

### Why it matters

Only for people who use the file as their conformance check. The severity is informational: the Hashstone interpreter itself applies the size limit before the version.
