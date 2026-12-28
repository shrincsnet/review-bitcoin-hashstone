# Changes and sources — Add 0xc2 vectors for OP_SUCCESSx stack limits, PICK/ROLL, large-item hashing and unexecuted multisig

Several script-level rules in the 0xc2 draft have no fixed test. These are the OP_SUCCESSx override of the 1,000-element limit, PICK/ROLL at the boundary indexes on large items, the four hash opcodes other than SHA256 on large items, and the unexecuted-branch exemption for multisig opcodes. Add targeted vectors and functional leaves for each.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Spend the single-OP_SUCCESSx leaf with 1,001 initial elements and expect success, next to the existing 1,001-element failure. | [FND-192875](https://shrincs.review/findings/FND-192875/) |
| `test/functional/feature_tapscript_c2.py` | Add OP_PICK/OP_ROLL leaves at index 0 and index 998 with 521- and 6,000-byte items, hashing the moved item and leaving a truthy final element. | [FND-193026](https://shrincs.review/findings/FND-193026/) |
| `test/functional/feature_tapscript_c2.py` | Add a leaf that checks RIPEMD160, SHA1, HASH160 and HASH256 digests of a 600-byte element and mine the spend. | [FND-193103](https://shrincs.review/findings/FND-193103/) |
| `test/functional/feature_tapscript_c2.py` | Add OP_CHECKMULTISIG and OP_CHECKMULTISIGVERIFY leaves in unexecuted (success) and executed (multisig error) branches. | [FND-193649](https://shrincs.review/findings/FND-193649/) |