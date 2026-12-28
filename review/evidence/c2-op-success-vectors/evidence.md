# Recorded evidence — Add OP_SUCCESSx vectors for P2MR, annex combinations and the full opcode range

Question: Should the 0xc2 vectors and functional tests exercise OP_SUCCESSx on P2MR, with a 0x50 annex, and across all opcode ranges?

## FND-189161 — Leaf 0xc2 vectors and functional tests never combine a 0x50 annex with OP_SUCCESSx

- Severity: **informational** · Reviews: 3
- Full record: [FND-189161](https://shrincs.review/findings/FND-189161/)

Across bip-tapscript-c2/test-vectors.json (200 rows), pq_script_assets.json (168 rows), and the BIP and node test suites, OP_SUCCESSx cases carry no 0x50 annex and every annex case runs an executable script without OP_SUCCESSx (0 combined rows; 0 P2MR OP_SUCCESSx rows).

### What is happening

This finding is about the leaf-version 0xc2 and P2MR test suites, not SHRINCS itself: no published vector or functional test pairs an `OP_SUCCESSx` leaf-0xc2 script with a trailing 0x50 annex. Across all 200 BIP vectors and 168 node asset rows, `OP_SUCCESSx` rows (73, 74, 82) carry no annex, annex rows execute non-`OP_SUCCESSx` scripts, and no P2MR vector or test uses `OP_SUCCESSx`.

### Why it matters

The reference node is correct, so there is no runtime defect today. Still, an independent verifier that rejects an annex on the `OP_SUCCESSx` path, checks stack limits or sigops budgets whenever an annex is present, or omits `OP_SUCCESSx` on P2MR leaves passes every vector and test while disagreeing with consensus.

## FND-189846 — No P2MR vector or node test executes OP_SUCCESSx or checks its precedence over stack limits

- Severity: **informational** · Reviews: 3
- Full record: [FND-189846](https://shrincs.review/findings/FND-189846/)

Across test-vectors.json, pq_script_assets.json, p2mr_spending.json, and all Bitcoin Core P2MR tests, zero witness-v2 spends contain OP_SUCCESSx, leaving OP_SUCCESSx acceptance, its precedence over the 6,000-byte element limit, and OP_SUCCESSx relay discouragement untested on P2MR.

### What is happening

This is not about SHRINCS itself; it is about the test-vector files and Bitcoin Core tests for P2MR and leaf version 0xc2. Zero P2MR spends in `bip-tapscript-c2/test-vectors.json` (0 of 16), `src/test/data/pq_script_assets.json` (0 of 36), `bip-0360/ref-impl/common/tests/data/p2mr_spending.json` (0 of 14 entries), `feature_p2mr.py`, `feature_tapscript_c2.py`, `pq_script_assets_tests.cpp`, or `large_stack_item_tests.cpp` contain any `OP_SUCCESSx` opcode. All three `OP_SUCCESSx` entries in both shared vector files (indices 73, 74, and 82, including the 6,001-byte `OP_SUCCESS187` precedence case) spend Taproot outputs only.

### Why it matters

An independent P2MR implementation that checks initial stack-element sizes before scanning for `OP_SUCCESSx`, or omits `OP_SUCCESSx` acceptance or relay discouragement on the witness-v2 path, passes every published vector and node test while diverging from consensus or relay policy.

## FND-192346 — Leaf 0xc2 vectors and tests exercise OP_SUCCESSx only at 187 and 210, not 80 or the 18 other values below 187

- Severity: **informational** · Reviews: 3
- Full record: [FND-192346](https://shrincs.review/findings/FND-192346/)

bip-tapscript-c2.md step 2.1 makes 87 opcodes OP_SUCCESSx in leaf 0xc2, 19 of them below 187 (80, 98, 126-129, ...). Both vector files and feature_tapscript_c2.py use only 187 and 210 in 0xc2, so an implementation that fails OP_RESERVED (80) or OP_CAT (126) there passes them all.

### What is happening

This concerns the 0xc2 vectors and tests, not SHRINCS. Of the 87 values, a 0xc2 spend is tested only with 187 and 210: both vector files and feature_tapscript_c2.py hold no others. feature_taproot.py tests every value, but only in leaf 0xc0. So OP_RESERVED (80), and the 18 other values below 187, are never tested in 0xc2.

### Why it matters

An implementation of 0xc2 that treats 80 as an opcode failing when executed, or 126 (OP_CAT) as disabled, or uses "187 to 254" as the set, passes every 0xc2 vector and test yet disagrees with step 2.1 on such spends. Bitcoin Core itself is correct: one shared check covers both leaf versions.
