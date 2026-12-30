# Changes and sources — Add OP_CODESEPARATOR vectors for leaf 0xc2 with non-default sighash and 32-byte keys

All OP_CODESEPARATOR rows in leaf 0xc2 use SIGHASH_DEFAULT, and none use a 32-byte key. Add positive and negative vectors for both cases to the shared vector files and the functional tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add success and wrong-position cases pairing an executed OP_CODESEPARATOR with SIGHASH_SINGLE, SIGHASH_NONE and SIGHASH_ALL\|ANYONECANPAY for SHRINCS keys. | [FND-342149](https://shrincs.review/findings/FND-342149/) |
| `test/functional/feature_tapscript_c2.py` | Add a leaf that runs OP_CODESEPARATOR before a 32-byte x-only key check, with a valid position-bound BIP340 signature and a rejected one made for the no-separator position. | [FND-343047](https://shrincs.review/findings/FND-343047/) |