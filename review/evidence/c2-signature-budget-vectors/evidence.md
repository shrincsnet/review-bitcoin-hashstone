# Recorded evidence — Add 0xc2 vectors for signature reuse, budget boundaries and hash-type sizes

Question: Should the 0xc2 vector files and functional tests cover repeated SHRINCS checks, OP_CHECKSIGADD budget exhaustion, the 549-byte 0xfe signature form, and 65-byte explicit hash types with 32-byte keys?

## FND-192550 — No 0xc2 vector or functional test checks a SHRINCS signature twice, so its charge on copies is untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-192550](https://shrincs.review/findings/FND-192550/)

Neither 0xc2 vector file (200 and 168 entries) nor the 0xc2 functional tests check one SHRINCS signature twice; the drain leaf copies a 1-byte signature and a 33-byte key. A per-element SHRINCS charge passes them all yet accepts 8 checks of one valid stateless signature (6,000 > 5,930 budget).

### What is happening

This finding concerns a gap in the 0xc2 test vectors and tests, not a defect in the SHRINCS signature scheme or in Bitcoin Core's charge. Neither vector file nor the three 0xc2 functional tests check one SHRINCS signature twice. In test/functional/feature_tapscript_c2.py, lines 248-261, the drain leaf uses OP_2DUP to copy a 1-byte signature and the 33-byte key key33, then checks the 5,777-byte stateless signature once. In bip-tapscript-c2/test-vectors.json and src/test/data/pq_script_assets.json, signatures are repeated only under 33-byte and 66-byte keys.

### Why it matters

The Implementation assumption (lines 257-275) asks implementations to share copies of elements above 520 bytes and compute each hash and truth value once per element; of signatures for the three defined key types, only SHRINCS ones exceed 520 bytes. One that extended that reuse to the SHRINCS check and its charge passes every vector and test above, yet accepts a valid stateless signature checked eight times (charge 6,000, budget 5,930), which Bitcoin Core rejects.

## FND-194798 — No exact-budget or exhaustion test ends in OP_CHECKSIGADD on a 0xc2 SHRINCS or P-521 key

- Severity: **informational** · Reviews: 3
- Full record: [FND-194798](https://shrincs.review/findings/FND-194798/)

All budget-boundary and exhaustion rows for 0xc2 SHRINCS and P-521 keys in both vector files end in OP_CHECKSIG; the OP_CHECKSIGADD rows have at least 56 units of slack, so charging 0 or 50 instead of 160, 750 or 201 in OP_CHECKSIGADD passes both vector files and the cited functional tests.

### What is happening

This is about the implementation's test suite, not about SHRINCS itself. In bip-tapscript-c2/test-vectors.json, the exact-budget, zero-budget and exhaustion rows using these keys end in OP_CHECKSIG, never OP_CHECKSIGADD; the SHRINCS and P-521 OP_CHECKSIGADD rows have at least 56 unused budget units. In test/functional/feature_tapscript_c2.py, feature_p521_tapscript.py and feature_p2mr.py, every exact-budget or exhaustion leaf ends in OP_CHECKSIG, and each leaf whose final check is OP_CHECKSIGADD expects success or a non-weight error. The exact OP_CHECKSIGADD budget tests in feature_taproot.py run under leaf version 0xc0 with 50-unit keys.

### Why it matters

An implementation that charges 0 or 50 in OP_CHECKSIGADD for 48- or 66-byte keys in leaf version 0xc2, while charging them correctly in OP_CHECKSIG and OP_CHECKSIGVERIFY, still reproduces every outcome in the two vector files and the cited functional tests.

## FND-194428 — Published c2 and script-asset vectors omit the 549-byte hash-type form at 0xfe

- Severity: **informational** · Reviews: 4
- Full record: [FND-194428](https://shrincs.review/findings/FND-194428/)

No: the 200-row c2 vector file and 168-row script-asset file cover exact sizes at 0x00, 0xfe and 0xff and the optional S+1 form at 0x00 and 0xff, but neither has a 549-byte signature starting 0xfe. The older P2MR fixture has one but uses shifted sizes and another script path.

### What is happening

The published transaction vector file, lines 1-202, and the node script-asset file, lines 1-7490, contain 548-, 4615- and 5777-byte signatures at indicators 0xfe, 0x00 and 0xff, but among those three indicators the S+1 form appears only at 0x00 and 0xff. Neither file has a 549-byte signature starting 0xfe.

### Why it matters

A c2 implementation that mishandles the optional trailing byte only at 0xfe would pass both pinned c2 vector sets. The omission is one cell in the boundary table, and the exact 548-byte rows still bind the size formula at 0xfe, so the practical risk is low.

## FND-194715 — No 0xc2 vector or test pairs a 65-byte explicit hash type with a 32-byte key

- Severity: **informational** · Reviews: 3
- Full record: [FND-194715](https://shrincs.review/findings/FND-194715/)

In both pinned vector files and PR 7 tests, non-empty 32-byte-key signatures in 0xc2 leaves are 64-byte defaults; 65-byte explicit hash types and trailing 0x00 rejection are tested only for 0xc0 leaves or 48/66-byte keys. The interpreter follows the spec, so this is an informational coverage gap.

### What is happening

This is a test-coverage gap in the reference implementation, not a scheme defect. No committed vector or pinned test deterministically exercises acceptance of a 65-byte explicit-hash-type signature under a 32-byte key in a leaf version 0xc2, or rejection of a trailing 0x00 for that key and leaf. The explicit hash-type and trailing-0x00 cases use 48-byte SHRINCS or 66-byte P-521 keys in 0xc2 leaves, or 32-byte keys only in 0xc0 leaves.

### Why it matters

The reference implementation handles the case correctly, so no consensus divergence is claimed. An independent verifier or future regression that rejects all explicit hash types or accepts a trailing 0x00 only on the 32-byte 0xc2 path would still pass every committed vector and test.
