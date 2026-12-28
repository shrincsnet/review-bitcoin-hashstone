# Recorded evidence — Add 0xc2 vectors for non-zero OP_CODESEPARATOR positions and non-default sighash with annex

Question: Should the 0xc2 vectors cover OP_CODESEPARATOR at non-zero opcode positions and annex spends using non-default sighash types?

## FND-186819 — 0xc2 vectors and functional tests only place OP_CODESEPARATOR at opcode position 0

- Severity: **informational** · Reviews: 3
- Full record: [FND-186819](https://shrincs.review/findings/FND-186819/)

All 4 OP_CODESEPARATOR rows in bip-tapscript-c2/test-vectors.json (rows 19, 20, 128, 129), all 4 in pq_script_assets.json (entries 19, 20, 153, 154), and both functional tests place 0xab at opcode index 0. None tests a non-zero position or unexecuted branch.

### What is happening

None of the published leaf-version 0xc2 test vectors or node functional tests places `OP_CODESEPARATOR` at a non-zero opcode position or inside an unexecuted conditional branch. Every `OP_CODESEPARATOR` case in both the specification vector file and the node test suite uses a three-opcode script with `OP_CODESEPARATOR` at index 0, testing only position 0 against the no-separator sentinel `0xffffffff`.

### Why it matters

Yes, for conformance testing across independent implementations. At index 0, the opcode index, the byte offset, and the executed-opcode count are all 0. An implementation that counts bytes instead of opcodes, counts only executed opcodes, or skips unexecuted `OP_IF` branches when incrementing the counter passes every published 0xc2 test vector and node functional test.

## FND-189811 — Leaf 0xc2 annex vectors and tests cover only SIGHASH_DEFAULT, omitting non-default sighash types

- Severity: **informational** · Reviews: 3
- Full record: [FND-189811](https://shrincs.review/findings/FND-189811/)

Across bip-tapscript-c2/test-vectors.json (200 rows), pq_script_assets.json (168 rows), and PR 7 tests, all four leaf-0xc2 annex cases use 132-byte SIGHASH_DEFAULT P-521 signatures; none combines a 0x50 annex with SIGHASH_ALL, NONE, SINGLE, or ANYONECANPAY.

### What is happening

This is a test coverage gap in the leaf version 0xc2 vector and test suites, not a defect in SHRINCS itself. Across test-vectors.json (rows 136-140), pq_script_assets.json (entries 161-165), and feature_p521_tapscript.py (lines 304-315), every 0xc2 annex spend uses a 132-byte SIGHASH_DEFAULT signature. No vector or test combines a 0x50 annex in a 0xc2 spend with SIGHASH_ALL, SIGHASH_NONE, SIGHASH_SINGLE, or SIGHASH_ANYONECANPAY.

### Why it matters

The reference interpreter is correct. However, an independent leaf version 0xc2 verifier or signer that sets the spend_type annex bit only for SIGHASH_DEFAULT, drops the annex hash on non-default hash types, or misorders the annex hash against ANYONECANPAY or SIGHASH_SINGLE fields passes every 0xc2 vector and test while disagreeing on valid spends.
