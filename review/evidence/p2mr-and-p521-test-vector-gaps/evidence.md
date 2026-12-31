# Recorded evidence — Add missing P521 key-length and P2MR control block / code separator test coverage

Question: Should the test suite add regression cases for 133-byte uncompressed P521 keys, truncated P2MR control blocks on multi-leaf outputs, and OP_CODESEPARATOR in P2MR spends?

## FND-330658 — p521_tests.cpp omits 133-byte uncompressed SEC1 key rejection that the parser accepts

- Severity: **informational** · Reviews: 3
- Full record: [FND-330658](https://shrincs.review/findings/FND-330658/)

P521Verify rejects any key not 66 bytes, its only defense against the parser that accepts 133-byte uncompressed SEC1 keys. The unit test rejects the 65- and 67-byte encodings but never a 133-byte key, so dropping the length guard would silently accept uncompressed keys.

### What is happening

The verifier's unit test rejects a key one byte short (a 65-byte key, p521_tests.cpp line 108) and a 67-byte compressed key (lines 109-114), but it never constructs a 133-byte uncompressed key. So the 66-byte guard is pinned only on the short and compressed sides, never on the uncompressed side that the parser accepts.

### Why it matters

If the 66-byte size guard were loosened or removed, a 133-byte uncompressed key would pass through to the parser, which parses and validates it, so the verifier would accept a key its own comment says is not a P-521 key in bip-tapscript-c2. No existing test would fail.

## FND-356186 — No P2MR entry in pq_script_assets.json executes OP_CODESEPARATOR, leaving P2MR position binding untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-356186](https://shrincs.review/findings/FND-356186/)

All 4 OP_CODESEPARATOR entries in src/test/data/pq_script_assets.json spend witness v1 Taproot outputs; none of the 36 witness v2 P2MR entries contains opcode 0xab in its leaf script, leaving P2MR code-separator position commitment untested.

### What is happening

This concerns the shared Bitcoin script test vectors rather than SHRINCS itself. Across all 168 entries of `src/test/data/pq_script_assets.json`, only four entries contain `OP_CODESEPARATOR` (entries 19-20 and 153-154), and all four spend witness version 1 Taproot outputs. None of the 36 witness version 2 P2MR entries (entries 86-121, lines 2787-6536) contains `OP_CODESEPARATOR` in its leaf script.

### Why it matters

The Core interpreter itself commits `m_codeseparator_pos` identically for P2MR and Taproot. However, `pq_script_assets.json` is the shared cross-implementation conformance suite replayed by `src/test/pq_script_assets_tests.cpp`. An independent verifier that hardcodes `0xFFFFFFFF` or miscounts opcode positions specifically on its witness version 2 P2MR path passes all 36 P2MR entries without failure.

## FND-356372 — No hashstone P2MR vector or test sends a 1-byte or truncated control block to a multi-leaf output

- Severity: **informational** · Reviews: 3
- Full record: [FND-356372](https://shrincs.review/findings/FND-356372/)

In bitcoin-hashstone's pq_script_assets.json and feature_p2mr.py, all five 1-byte P2MR control blocks spend matching single-leaf outputs and no failure case shortens a Merkle path, so skipping the root check when the path is empty passes every test.

### What is happening

This report concerns the bitcoin-hashstone P2MR test vectors and functional test, not the SHRINCS signature scheme. In pq_script_assets.json and feature_p2mr.py, all five 1-byte control-block rows spend single-leaf outputs matching their tapleaf hash, while every P2MR control-block failure keeps the depth, uses an invalid length, lengthens the path, or fails before reading a control block. No vector or test truncates a Merkle path or sends a 1-byte control block to a multi-leaf output.

### Why it matters

The interpreter checks the root for m = 0. Because one-leaf trees execute normally, a 1-byte control block is well-formed; an implementation that compares the root only for non-empty paths passes every test while accepting unproved leaves on any P2MR output.
