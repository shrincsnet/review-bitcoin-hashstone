# Recorded evidence — Add missing SHRINCS sighash, vout, annex and unknown-key CHECKSIGADD vectors

Question: Should the shared PQ script vectors include cases that a partially wrong verifier currently passes?

## FND-359080 — No signed annex row in pq_script_assets.json carries a non-zero payload byte after 0x50

- Severity: **informational** · Reviews: 3
- Full record: [FND-359080](https://shrincs.review/findings/FND-359080/)

In pq_script_assets.json (168 rows) and bip-tapscript-c2/test-vectors.json (200 rows), every signature-checked annex after 0x50 is empty (rows 94, 95) or all-zero (rows 161-164: 39 or 40 zero bytes); the lone non-zero annex (row 96, 0x5001) runs under unknown leaf 0xc4, skipping sighash.

### What is happening

Of 168 entries in src/test/data/pq_script_assets.json, eight carry a 0x50 annex element, and none commits a non-zero payload byte into a signature hash:

- Rows 94, 95, and 119 use a bare one-byte 0x50 (empty payload; row 119 fails before hashing).
- Rows 161-164 use 0x50 plus 39 or 40 zero bytes (from ANNEX = b"\x50" + bytes(40) in test/functional/feature_p521_tapscript.py line 63; row 162 verifies two signatures before failing weight on its third check).
- Row 96 carries 0x5001, but uses unknown leaf version 0xc4, which succeeds without running script or computing a signature hash.

The same four all-zero rows are the only annex entries in bip-tapscript-c2/test-vectors.json.

### Why it matters

The reference node hashes the full annex correctly, and length-dropping verifiers still fail rows 161-163. However, a verifier tested against these shared files passes every row if it zero-fills, permutes, or (inside executed leaves) rejects non-zero annex payload bytes.

## FND-366614 — No spend in the shared script vectors has a vout above 44, so a verifier keeping one byte of it passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-366614](https://shrincs.review/findings/FND-366614/)

All 170 inputs of the 168 shared script vectors have a vout from 0 to 44. Code that keeps only the low 8 or 16 bits of vout and still writes four bytes hashes the same data on every row. Big-endian and shortened encodings are caught by valid signed rows.

### What is happening

This concerns the script vectors for the new leaf version, not SHRINCS itself. Every input in the file has a vout between 0 and 44. The upper three bytes of vout are therefore always zero. Code that keeps only the low byte of vout, then writes four bytes, hashes exactly the same data on every row.

Byte order is tested. Most rows have a vout of 1, so a big-endian vout, or one written in fewer than four bytes, makes valid spends fail.

### Why it matters

No implementation was seen to get this wrong, and the node passes the whole outpoint to its hash. The gap matters to someone relying on this file alone: their verifier could pass every row and still reject a valid spend of output 256 or later, which would split it from the network.

## FND-369834 — pq_script_assets.json never tests a valid SHRINCS signature over NONE or ANYONECANPAY

- Severity: **informational** · Reviews: 4
- Full record: [FND-369834](https://shrincs.review/findings/FND-369834/)

All 14 valid SHRINCS signatures in pq_script_assets.json use no byte, SIGHASH_ALL or SIGHASH_SINGLE. None uses SIGHASH_NONE (0x02) or SIGHASH_ANYONECANPAY (0x81-0x83), which the verifier accepts and the reference vectors cover; a verifier that mishandles them passes every SHRINCS row.

### What is happening

This is a test-coverage gap in the bitcoin-hashstone/bitcoin branch, not a defect in the SHRINCS scheme. The verifier's SHRINCS path (interpreter.cpp lines 1906-1928) accepts the same six hash types as its P-521 path, so SIGHASH_NONE (0x02) and SIGHASH_ANYONECANPAY (0x81-0x83) are valid for SHRINCS signatures, yet no row holds a valid SHRINCS signature over any of them.

### Why it matters

An implementation mishandling those four types - rejecting them or committing the wrong data - agrees with every SHRINCS row. The node's digest code is shared across schemes, so the P-521 rows partly cover it, but a SHRINCS-only implementation or key-version-conditional change is not covered. The reference vectors sign SHRINCS with each missing type (bip-tapscript-c2/test-vectors.json lines 182-186), the text promises "each hash type" for the c2 group (bip-tapscript-c2.md lines 508-510), and the test runner reads only `pq_script_assets.json` (pq_script_assets_tests.cpp line 79).

## FND-375244 — pq_script_assets.json c2/unknownadd omits empty-sig zero-increment check

- Severity: **informational** · Reviews: 3
- Full record: [FND-375244](https://shrincs.review/findings/FND-375244/)

At hashstone b469e9c9, pq_script_assets.json row 29 (c2/unknownadd, line 614) checks OP_CHECKSIGADD on a 49B unknown-type key only with a 600B non-empty sig adding 1. No 0xc2 row checks an empty sig adding 0 for an unknown key type, leaving that branch untested.

### What is happening

No test row exercises `OP_CHECKSIGADD` with an empty signature against an unknown 49-byte `0xc2` public key to confirm that the counter stays at 0. The empty-signature unknown-key row uses `OP_CHECKSIG` instead, and the empty-signature `OP_CHECKSIGADD` row uses a known 48-byte SHRINCS key.

### Why it matters

An alternative or refactored interpreter that handles unknown key types by unconditionally adding 1 in `OP_CHECKSIGADD` without checking whether the signature is empty would still pass every single row of the shared script-asset fixture file.
