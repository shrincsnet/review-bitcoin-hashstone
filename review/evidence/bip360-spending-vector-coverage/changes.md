# Changes and sources — Add missing BIP 360 spending vectors (annex, codeseparator, hash types, control block, node-only rows)

The published vectors never use an annex over 41 bytes, never execute OP_CODESEPARATOR, include only one invalid hash-type row and no explicit 65-byte 0x00 signature row, never spend a one-leaf output with a 33-byte control block, and miss 11 behaviors plus a 0xc2 relay row that exist only in pq_script_assets.json. Verifiers with the corresponding bugs currently pass every row. This PR adds the missing rows.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Spend with 253-byte and 300-byte annexes, signed over the annex (accepted) and without it (rejected), to exercise the multi-byte length prefix. | [FND-198183](https://shrincs.review/findings/FND-198183/) |
| `test/functional/feature_p2mr.py` | Spend a one-leaf output with a 33-byte control block and expect a witness program mismatch, so a Taproot-shaped fallback at 33 bytes would be caught. | [FND-197786](https://shrincs.review/findings/FND-197786/) |