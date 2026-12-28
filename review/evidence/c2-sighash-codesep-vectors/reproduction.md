# Reproduction — Add 0xc2 vectors for non-zero OP_CODESEPARATOR positions and non-default sighash with annex

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:239-240` (`codesep_pos definition in 0xc2 signature message`) — FND-186819
- `bip-tapscript-c2/test-vectors.json:21-22` (`c2/codesep rows 19 and 20 (0-indexed) at opcode position 0`) — FND-186819
- `src/test/data/pq_script_assets.json:21-22` (`c2/codesep entries 19 and 20 (0-indexed) at opcode position 0`) — FND-186819
- `test/functional/feature_tapscript_c2.py:316-375` (`codesep leaf and position-0 assertions`) — FND-186819
- `test/functional/feature_p521_tapscript.py:125-291` (`p521 codesep leaf and position-0 assertions`) — FND-186819
- `bip-tapscript-c2.md:225-240` (`Signature message inherits BIP341 common signature message for all valid hash_type values`) — FND-189811
- `bip-tapscript-c2/test-vectors.json:138-142` (`Rows 136-140: only leaf-0xc2 annex cases in test-vectors.json, all 132-byte SIGHASH_DEFAULT`) — FND-189811
- `src/test/data/pq_script_assets.json:7343-7449` (`Entries 161-165: only leaf-0xc2 annex cases in pq_script_assets.json, all 132-byte SIGHASH_DEFAULT`) — FND-189811
- `src/script/interpreter.cpp:1631-1686` (`SignatureHashSchnorr spend_type low bit, ANYONECANPAY input fields, m_annex_hash, and SIGHASH_SINGLE`) — FND-189811
- `test/functional/feature_p521_tapscript.py:227-252` (`Non-default, undefined, and unmatched SIGHASH_SINGLE tests all omit annex`) — FND-189811
- `test/functional/feature_p521_tapscript.py:304-315` (`Annex attempts omit hash_type and default to SIGHASH_DEFAULT (0)`) — FND-189811
- `test/functional/feature_tapscript_c2.py:329-372` (`SHRINCS 0xc2 sighash tests contain no annex cases`) — FND-189811
- `test/functional/feature_p2mr.py:155-158` (`sighash() hardcodes hash_type=0; annex cases at L203-209 only cover 0xc0 and 0xc4`) — FND-189811
- `test/functional/feature_taproot.py:1157-1161` (`Future-leaf-versions loop skips LEAF_VERSION_TAPSCRIPT_C2 (0xc2); earlier sighash loops only cover k`) — FND-189811
- `src/test/pq_script_assets_tests.cpp:75-122` (`Unit test replays pq_script_assets.json entries verbatim`) — FND-189811
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1555-1610` (`Core-vs-rbitcoin interop results contain only the five default-sighash P-521 annex cases`) — FND-189811

## Suggested fix for FND-186819

Add positive and negative 0xc2 test vectors (for both SHRINCS and P-521 keys) where `OP_CODESEPARATOR` is preceded by a multi-byte data push (separating byte offset from opcode index) and preceded by an unexecuted `OP_IF OP_CODESEPARATOR OP_ENDIF` branch (separating executed-only counts from total opcode index).

## Suggested fix for FND-189811

Add leaf version 0xc2 annex vectors and functional tests with explicit non-default hash types covering SIGHASH_ALL, SIGHASH_NONE, SIGHASH_SINGLE, and SIGHASH_ANYONECANPAY (including 0x83, which pairs per-input fields before the annex hash with a single-output hash after it), plus a negative case omitting the annex from signing.
