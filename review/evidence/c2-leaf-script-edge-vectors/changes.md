# Changes and sources — Add 0xc2 leaf vectors for large pushes, OP_SUCCESSx, OP_VERIF and 0xc2 stack-element comparisons

No stored test covers inline pushes above 520 bytes followed by OP_SUCCESSx, an oversized push in an unexecuted branch before a success opcode, OP_VERIF or OP_VERNOTIF in unexecuted branches, or comparison of two separate large elements. This PR adds those cases to pq_script_assets.json and feature_tapscript_c2.py.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add leaves and spends for 521/5778/6000-byte OP_PUSHDATA2/4 pushes before OP_SUCCESS80, and for an oversized push in an unexecuted OP_IF before a success opcode, also checked against the discourage-success policy. | [FND-188581](https://shrincs.review/findings/FND-188581/) · [FND-199661](https://shrincs.review/findings/FND-199661/) |
| `test/functional/feature_tapscript_c2.py` | Add OP_VERIF and OP_VERNOTIF in an unexecuted branch, expecting the bad-opcode error. | [FND-190688](https://shrincs.review/findings/FND-190688/) |
| `test/functional/feature_tapscript_c2.py` | Add seven OP_EQUAL/OP_EQUALVERIFY spends comparing two separate large elements (equal, last-byte, first-byte and length differences). | [FND-190063](https://shrincs.review/findings/FND-190063/) |