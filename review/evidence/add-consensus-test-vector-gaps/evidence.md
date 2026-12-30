# Recorded evidence — Add missing P2MR root-check and 0xc2 OP_IF/OP_NOTIF test vectors

Question: Should the P2MR and tapscript-c2 test suites include vectors that catch a one-byte Merkle root mismatch and valid OP_IF/OP_NOTIF arguments in 0xc2?

## FND-336873 — No P2MR test spends a program one byte off its Merkle root; comparing 31 of the 32 bytes passes them all

- Severity: **informational** · Reviews: 3
- Full record: [FND-336873](https://shrincs.review/findings/FND-336873/)

At bitcoin-hashstone b469e9c9, making the P2MR root check at interpreter.cpp L2246 compare only the first 31 bytes lets a spend whose program differs from the root in its last byte through, yet the whole unit suite and the P2MR functional tests pass: their mismatched programs differ in every byte.

### What is happening

No pinned test spends a program that differs from the root in only some bytes. The two spends that fail at this comparison (test/functional/feature_p2mr.py lines 198-201 and their vector rows) carry programs that differ from the root in every byte. When line 2246 compares only the first 31 bytes, a spend whose program differs in its last byte is accepted, yet the whole unit suite and the three P2MR functional tests still pass.

### Why it matters

The pinned comparison is correct. But the check that binds a spend to its output is guarded only against wholesale mismatches, so a change that compares fewer bytes would ship with the tests green. This cost is argued, not run.

## FND-337086 — No 0xc2 test or vector runs OP_IF or OP_NOTIF with a valid argument; rejecting 0x01 in 0xc2 passes them all

- Severity: **informational** · Reviews: 2
- Full record: [FND-337086](https://shrincs.review/findings/FND-337086/)

At hashstone-rest b469e9c9 the only 0xc2 OP_IF row expects 0x02 to fail. A node that rejects 0x01 in 0xc2, inverts the branch, or rejects the empty argument passes every pinned test; rejecting 0x01 also passes bip-tapscript-c2's own vectors. Five added rows catch all three.

### What is happening

The tests check only the failing case: one 0xc2 row gives OP_IF the byte 0x02 and expects an error. No
row runs OP_IF or OP_NOTIF with 0x01 or an empty argument. A node changed to reject 0x01 in 0xc2, to
reject the empty argument, or to take the wrong branch passes every pinned test; rejecting 0x01 also
passes the draft's own vector file.

### Why it matters

The pinned code is right. But each change would reject valid 0xc2 spends, and the wrong branch would
also accept invalid ones, and nothing in the tests or the vectors would say so.
