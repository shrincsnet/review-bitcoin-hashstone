# Recorded evidence — Add OP_CODESEPARATOR vectors for leaf 0xc2 with non-default sighash and 32-byte keys

Question: Should leaf 0xc2 vectors and functional tests cover OP_CODESEPARATOR combined with non-default sighash flags and with 32-byte x-only keys?

## FND-342149 — Leaf 0xc2 vectors and tests never pair OP_CODESEPARATOR with a non-default sighash

- Severity: **informational** · Reviews: 3
- Full record: [FND-342149](https://shrincs.review/findings/FND-342149/)

All four OP_CODESEPARATOR rows in pq_script_assets.json (rows 19, 20, 153, 154) and both 0xc2 functional tests sign only with SIGHASH_DEFAULT. Non-default sighash flags (0x01-0x03, 0x81-0x83) appear only on separator-free leaves, leaving combined sighash-and-codeseparator framing untested.

### What is happening

In the `bitcoin-hashstone/bitcoin` shared 0xc2 test vectors and functional tests, every `OP_CODESEPARATOR` spend uses `SIGHASH_DEFAULT` with no explicit hash-type byte. All four `OP_CODESEPARATOR` rows in `src/test/data/pq_script_assets.json` (rows 19, 20, 153, and 154) carry bare default signatures, and every explicit non-default sighash row uses a separator-free leaf. Both `test/functional/feature_tapscript_c2.py` (lines 373-375) and `test/functional/feature_p521_tapscript.py` (lines 287-291) split the two features the same way.

### Why it matters

`SignatureHashSchnorr` itself orders the fields properly, so no consensus bug exists in this implementation today. However, an alternative verifier that omits or misplaces `m_codeseparator_pos` inside a `SIGHASH_ANYONECANPAY`, `SIGHASH_NONE`, or `SIGHASH_SINGLE` branch still passes all 168 shared vectors and both functional tests.

## FND-343047 — No leaf-0xc2 vector or test binds OP_CODESEPARATOR for a 32-byte x-only key

- Severity: **informational** · Reviews: 2
- Full record: [FND-343047](https://shrincs.review/findings/FND-343047/)

In bitcoin-hashstone/bitcoin, interpreter.cpp binds OP_CODESEPARATOR for 32-byte keys in leaf 0xc2 via CheckSchnorrSignature, but zero vectors in pq_script_assets.json (168) or bip-tapscript-c2/test-vectors.json (200) and zero tests pair OP_CODESEPARATOR with a 32-byte key in leaf 0xc2.

### What is happening

This is a test-coverage gap in the `bitcoin-hashstone/bitcoin` and `bip-tapscript-c2` leaf-version `0xc2` vector corpora and tests, not a defect in SHRINCS itself. The reference interpreter in `src/script/interpreter.cpp` binds `OP_CODESEPARATOR` properly for 32-byte x-only keys in leaf `0xc2`, rejecting a signature made as if no separator ran. However, no vector in `src/test/data/pq_script_assets.json` or `bip-tapscript-c2/test-vectors.json` and no unit or functional test executes `OP_CODESEPARATOR` before a 32-byte key check in leaf `0xc2`. All four `0xc2` separator rows use 48-byte SHRINCS or 66-byte P-521 keys.

### Why it matters

The reference interpreter has no consensus bug because the 32-byte arm shares `CheckSchnorrSignature` with leaf `0xc0`. However, an independent `0xc2` implementation or future refactor that hardcodes `codesep_pos = 0xffffffff` for 32-byte keys in leaf `0xc2` passes every published vector and test while disagreeing with the specification.
