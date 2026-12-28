# Recorded evidence — Add 0xc2 vectors varying nVersion, nLockTime and key versions across inputs

Question: Should the 0xc2 vectors include a transaction with non-default version and lock time, and a multi-input spend with different key versions?

## FND-200415 — Every shared 0xc2 vector uses nVersion 2 and nLockTime 0, leaving both signature-message fields untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-200415](https://shrincs.review/findings/FND-200415/)

All 200 rows of bip-tapscript-c2/test-vectors.json (134 c2/), all 168 of pq_script_assets.json (86 c2/) and all 14 transactions of p2mr_spending.json carry nVersion 2 and nLockTime 0; the other pinned banks hold no transaction. Hardcoding those two SigMsg fields passes every row.

### What is happening

All 200 rows of bip-tapscript-c2/test-vectors.json and all 168 rows of pq_script_assets.json use version 2 and lock time 0, as do the 14 transactions of the P2MR spending bank; the other banks hold no transaction. No published case varies either field, so the two four-byte values in the signature message are never distinguished from constants.

### Why it matters

No published result is wrong. But a verifier that ignores the transaction's version and lock time and substitutes 2 and 0 would reproduce every one of the 392 rows while diverging from the specified message on any transaction with another version or a non-zero lock time.

## FND-196791 — No test vector or functional test spends two inputs of different key versions

- Severity: **informational** · Reviews: 4
- Full record: [FND-196791](https://shrincs.review/findings/FND-196791/)

Only two of the 200 BIP and 168 node vectors are multi-input, both SIGHASH_SINGLE rejections with identical prevout scripts and one key version in the checked leaf. Functional tests use one input or two of one leaf; paired key types share one leaf, so shared hashes go unchecked across key versions.

### What is happening

This issue concerns test coverage, not the validation rule itself. No checked transaction spends two inputs with different key versions. Of the 200 entries in bip-tapscript-c2/test-vectors.json, only two have more than one input or output (lines 5 and 109); both are two-input SIGHASH_SINGLE rejections whose two prevouts are the same scriptPubKey, with the checked input's leaf using SHRINCS keys in one row and P-521 keys in the other. src/test/data/pq_script_assets.json repeats these two rows (lines 62-83, 6741-6762). Functional-test transactions spend one input, or two inputs of the same leaf (feature_tapscript_c2.py, lines 202-214; feature_p521_tapscript.py, lines 239-252); paired key types occur only within one leaf (feature_p2mr.py, lines 313-315, 353-357).

### Why it matters

An implementation that computes the prevout or amount fields of BIP341's common signature message differently for 0x03 and 0x04 keys passes every checked vector and functional test; no transaction checks those common fields across two key versions.
