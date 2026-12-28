# Changes and sources — Extend 0xc2 functional tests for CHECKMULTISIGVERIFY, MINIMALIF and SEC1 P-521 keys

The functional tests define the error constants but never trigger OP_CHECKMULTISIGVERIFY or non-minimal OP_IF and OP_NOTIF arguments. They also send no 67- or 133-byte SEC1 P-521 keys through 0xc2. This PR adds those node-level tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds OP_CHECKMULTISIGVERIFY and OP_NOTIF leaves, and non-minimal 521- and 6000-byte arguments to OP_IF and OP_NOTIF, with the expected script errors. | [FND-186986](https://shrincs.review/findings/FND-186986/) |
| `test/functional/feature_p521_tapscript.py` | Adds 67-byte and 133-byte SEC1 key leaves with block cases (empty signature false, non-empty accepted) and a relay check that standard flags reject them. | [FND-187816](https://shrincs.review/findings/FND-187816/) |