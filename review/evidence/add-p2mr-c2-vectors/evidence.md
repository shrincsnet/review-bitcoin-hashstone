# Recorded evidence — Add P2MR 0xc2 vectors for empty-stack spends, annex and exact budget

Question: Should the P2MR 0xc2 path have vectors for no-argument spends, cleanstack, annex and exact sigops budget?

## FND-198616 — Pinned 0xc2 vectors omit a P2MR no-argument spend and an empty-stack cleanstack row

- Severity: **informational** · Reviews: 3
- Full record: [FND-198616](https://shrincs.review/findings/FND-198616/)

Both files have valid two-element-witness 0xc2 Taproot rows and invalid no-argument rows, but no P2MR 0xc2 row has an empty initial stack. The only two-element P2MR success row is leaf 0xc4; the only cleanstack row (node 114) is leaf 0xc0 with 999 initial elements and leaves 999.

### What is happening

Both files contain valid two-element-witness 0xc2 Taproot rows (BIP rows 68, 70, 72, 74, 151; node rows 68, 70, 72, 74) and invalid no-argument rows 69 and 75. No P2MR 0xc2 row has an empty initial stack: all 16 BIP P2MR rows and all 11 node P2MR 0xc2 rows provide at least one argument. The only two-element P2MR success row is unexecuted leaf version 0xc4 (node row 89). Neither file has an empty-final-stack failure carrying the cleanstack string; the only cleanstack row (node 114) is leaf version 0xc0 with 999 initial elements and leaves 999 elements.

### Why it matters

An implementation requiring at least one P2MR initial element, or reporting the false/empty top stack element error for an empty final stack, would pass every vector although the specification permits such P2MR spends and distinguishes the two failures. This is a coverage gap, not a consensus break.

## FND-188980 — P2MR 0xc2 vectors omit exact sigops budget, CompactSize prefix sensitivity, and SHRINCS budget exhaustion

- Severity: **informational** · Reviews: 3
- Full record: [FND-188980](https://shrincs.review/findings/FND-188980/)

All 9 exact sigops-budget (0 / -1) vectors in bip-tapscript-c2/test-vectors.json — including the SHRINCS 3-byte CompactSize pairs — are P2TR spends. Across all 16 p2mr/ rows (and 36 in pq_script_assets.json), none tests an exact budget, CompactSize prefixes, or SHRINCS exhaustion.

### What is happening

All nine exact-budget (0 or -1 remaining) vectors — including the SHRINCS boundary pairs that rely on 3-byte CompactSize prefixes for 5,777-byte signatures — are Taproot spends. None of the 16 P2MR rows in the specification vectors, and none of the 36 P2MR rows in the reference node's script-asset vectors or P2MR test, checks an exact budget boundary or any SHRINCS budget exhaustion on P2MR. The lone P2MR budget failure misses by 511 units using only small items, while every passing P2MR spend has at least 56 units of slack (and raw witness bytes already exceed the total charge).

### Why it matters

The reference node shares one budget helper across Taproot and P2MR, so it is unaffected. An independent P2MR implementation, however, could omit the 50-unit offset, drop all CompactSize prefixes (undercounting 5,777-byte signatures by 2 bytes each), and charge 0 for SHRINCS while still passing every P2MR vector.

## FND-187427 — No annex case runs a 0xc2 SHRINCS or P2MR 0xc2 spend in the vectors or PR 7 tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-187427](https://shrincs.review/findings/FND-187427/)

bip-tapscript-c2/test-vectors.json has 4 annex rows, all p521/tapscript; none of the 134 c2/ or 16 p2mr/ rows has an annex. feature_tapscript_c2.py never adds one and feature_p2mr.py adds annex only to secp 0xc0 and 0xc4 leaves.

### What is happening

No row or test runs an annex on a 0xc2 leaf. The four annex rows are all
p521/tapscript; none of the 134 c2/ or 16 p2mr/ rows has one, and the p2mr/
rows covering SHRINCS, P-521 and 0xc2 leaves carry none. feature_tapscript_c2.py
never adds an annex. feature_p2mr.py adds annex only on its secp 0xc0 leaf
and its 0xc4 future leaf, plus one malformed short stack and a relay check,
never on the 0xc2 leaves in its SHRINCS and P-521 tests. The unit test replays
pq_script_assets.json, whose 8 annex rows likewise avoid 0xc2 leaves.

### Why it matters

Test coverage only; the verifier handles annexes in its shared path. But
annex weight accounting and the TapSighash commitment for a 48-byte SHRINCS
0xc2 spend or a P2MR 0xc2 spend are unpinned, so a port with an annex bug
confined to those leaf kinds passes every pinned case.
