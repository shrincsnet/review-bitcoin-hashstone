# Changes and sources — Test Taproot leaf 0xc2 spends under odd output-key parity deterministically

The feature tests build one Taproot output from a random internal key, and all 132 P2TR rows in the asset file have control bit 0 clear. The odd-parity case therefore gets tested only some of the time, and never in the unit test. Make both parities deterministic and add rows to the asset file.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | The main Taproot output is now forced to even parity, and a second odd-parity output (control byte 0xc3) is funded and spent in blocks and through relay, including the 0xc2 and 0xc0 item-size limits that policy selects from the masked leaf version. | [FND-243267](https://shrincs.review/findings/FND-243267/) |
| `test/functional/feature_p521_tapscript.py` | KeyCase now builds an even-parity and an odd-parity Taproot output over the same leaves, and a new test spends a P-521 0xc2 leaf under the odd one, with valid and altered signatures in blocks and a relay check. | [FND-243267](https://shrincs.review/findings/FND-243267/) |