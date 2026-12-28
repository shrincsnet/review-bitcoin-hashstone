# Changes and sources — Add 0xc2 vectors varying nVersion, nLockTime and key versions across inputs

Every shared 0xc2 vector uses nVersion 2 and nLockTime 0, and the only multi-input rows are SIGHASH_SINGLE rejections. Hardcoding those fields, or sharing hashes across key versions, goes unnoticed. Add valid spends that vary them.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Let spends set the transaction version and lock time, and add a 0xc2 spend with nVersion 1 and nLockTime 100 so both signature-message fields are exercised. | [FND-200415](https://shrincs.review/findings/FND-200415/) |
| `test/functional/feature_tapscript_c2.py` | Add an input-position argument to the sighash helper and a two-input spend that mixes a secp256k1 leaf with a SHRINCS leaf, dumping both inputs as asset entries. | [FND-196791](https://shrincs.review/findings/FND-196791/) |