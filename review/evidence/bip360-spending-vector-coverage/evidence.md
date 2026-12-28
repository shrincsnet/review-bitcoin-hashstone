# Recorded evidence — Add missing BIP 360 spending vectors (annex, codeseparator, hash types, control block, node-only rows)

Question: Should p2mr_spending.json (and the c2 vectors) be extended so that common verifier shortcuts around the annex, OP_CODESEPARATOR, hash-type checks and control-block parsing fail at least one vector?

## FND-198183 — No annex vector reaches 253 bytes, leaving multi-byte CompactSize framing untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-198183](https://shrincs.review/findings/FND-198183/)

Across the three published vector files, the largest annex is 41 bytes. No vector tests an annex of 253 bytes or more, so the 0xfd plus two-byte length prefix used when the annex is hashed is unexercised.

### What is happening

No vector in the three files tests the second case. p2mr_spending.json has one 11-byte annex (lines 140, 154); bip-tapscript-c2/test-vectors.json has four annex rows of 40 or 41 bytes (lines 138-141); pq_script_assets.json has eight annex rows of 1, 1, 2, 1, 41, 40, 41 and 41 bytes (annex strings at lines 2969, 2991, 3011, 6492, 7360, 7381, 7403, 7424). The maximum is 41 bytes, so every tested annex uses a one-byte length prefix.

### Why it matters

Only test coverage: the reference code handles all lengths correctly, so no spend is misvalidated. But an implementation writing the annex length in one byte, or in big-endian order, passes every vector while disagreeing with the specified hash for an annex of 253 bytes or more. Independent signers and verifiers using these files are affected.

## FND-187588 — p2mr_spending.json covers non-default hash types but no OP_CODESEPARATOR row

- Severity: **informational** · Reviews: 3
- Full record: [FND-187588](https://shrincs.review/findings/FND-187588/)

p2mr_spending.json has hashType 1, 2, 3, 129, 130 and 131 rows, but no vector executes OP_CODESEPARATOR: 0 of 12 spend leaves and 0 of 9 invalid-spend scripts contain 0xab, and all 10 sigMsg values end ffffffff. A verifier that hardcodes the codeseparator position passes every vector.

### What is happening

At bitcoin-hashstone/bips PR 4 (commit 621d3bb8), p2mr_spending.json includes
every defined non-default sighash type (SIGHASH_ALL as hashType 1,
SIGHASH_SINGLE as 3, SIGHASH_NONE as 2, and their ANYONECANPAY forms 129, 130
and 131) and an undefined hash type 0x80 rejection row, but no vector executes
OP_CODESEPARATOR. None of the leaf scripts in the 3 scriptPathSpending groups
or in the 11 invalidSpending rows contains opcode 0xab, and all 10 sigMsg
values end in 0xffffffff.

### Why it matters

Test coverage only: the pinned PR 7 sighash writes m_codeseparator_pos
correctly (L1682-1683). A verifier that always serialized 0xffffffff for
m_codeseparator_pos at L1683 would pass every vector in p2mr_spending.json,
because no spend ever changes the value from its initial 0xffffffff (L561).
The companion file bip-tapscript-c2/test-vectors.json at the same commit does
have 4 rows with OP_CODESEPARATOR (rows 19, 20, 128 and 129), so the PR 4
vector corpus covers the position elsewhere, just not in the P2MR spend file.

## FND-189817 — p2mr_spending.json fails to isolate defined hash-type and explicit 0x00 checks

- Severity: **informational** · Reviews: 4
- Full record: [FND-189817](https://shrincs.review/findings/FND-189817/)

p2mr_spending.json has one invalid hash-type row (0x80), signed over Bitcoin Core's 131-byte helper message rather than BIP 341's 163-byte SigMsg, and zero explicit 65-byte 0x00 rows. A BIP 341 verifier omitting either hash-type check still passes every row.

### What is happening

This finding is about BIP 360 P2MR test vectors, not SHRINCS itself. Because 0x80 makes Bitcoin Core's helper (131 bytes) and BIP 341's SigMsg steps (163 bytes) disagree, a BIP 341 verifier that omits the hash-type check still rejects this row by signature. The file also omits any 65-byte explicit 0x00 row and any undefined hash type where both message rules agree.

### Why it matters

A P2MR verifier tested for accept or reject against p2mr_spending.json can omit the explicit 0x00 check or, under BIP 341's SigMsg steps, the defined hash-type check and pass every invalidSpending row. Bitcoin Core enforces both checks before signature verification, so this is a vector coverage gap.

## FND-196114 — BIP 360 spending vectors do not cover all 25 P2MR rows unique to pq_script_assets.json

- Severity: **informational** · Reviews: 3
- Full record: [FND-196114](https://shrincs.review/findings/FND-196114/)

No. Of the 25 P2MR rows only in pq_script_assets.json, 14 have an analogous behavior in p2mr_spending.json and 11 do not: empty-signature failure, uncovered annex, 0xc4 with annex, 2-of-2 leaf rows, stack-limit cases, and inactive P2MR. The 26th row is a 0xc2 relay case absent from BIP 360 vectors.

### What is happening

This finding is about the BIP 360 reference vectors, not the SHRINCS scheme. bip-0360/ref-impl/common/tests/data/p2mr_spending.json has only 0xc0 and 0xfa leaf versions and single-key CHECKSIG scripts. Eleven of the 25 P2MR behaviors found only in pq_script_assets.json have no analogous row: empty-signature failure, annex not covered by the signature, 0xc4 with annex, 2-of-2 leaf rows, 521-byte and 1001-element initial stacks, the non-0xc0 stack-limit exemption, the 999-by-520-byte initial-stack run, and inactive P2MR acceptance. The other 14 are covered.

### Why it matters

A verifier checked only against the BIP 360 spending file can omit the 520-byte element limit, the 1000-element initial stack limit, the exactly-one-element rule, or the exemption of future leaf versions from those limits and still pass every row. Those P2MR consensus behaviors are absent from the BIP 360 spending file.

## FND-197786 — BIP 360 test vectors never spend a one-leaf output with a 33-byte control block

- Severity: **informational** · Reviews: 3
- Full record: [FND-197786](https://shrincs.review/findings/FND-197786/)

In the BIP 360 0.13.0 vectors and the node functional test, no case spends a one-leaf P2MR output with a Taproot-shaped 33-byte control block. A parser that falls back to that shape at exactly 33 bytes passes every pinned case.

### What is happening

This concerns the BIP 360 0.13.0 test data and the node's functional test, not the BIP text. No invalid case spends a one-leaf output with a 33-byte block. A verifier that also tries the Taproot reading at exactly 33 bytes would wrongly accept it and still pass every listed case.

### Why it matters

Only for people porting BIP 360 from Taproot code. A depth-one spend, which all valid vectors with 33 bytes cover, still verifies under the strict reading, so the fallback hides behind them. Such a parser would accept spends the BIP calls invalid. Impact is a test gap, informational.
