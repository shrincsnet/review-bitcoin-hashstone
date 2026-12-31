# Changes and sources — Add 0xc2 vectors for false final items, annex hashing, NUMEQUAL and empty-key CHECKSIGADD

Several interpreter behaviors currently pass any mutation because no vector exercises them. Add rows for 1-byte and 520-byte false final items, a signed annex with a nonzero payload, OP_NUMEQUAL on differently encoded equal numbers, empty-key OP_CHECKSIGADD, and a P2TR secp256k1+SHRINCS 2-of-2 CHECKSIGADD leaf.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add one-byte and 520-byte negative-zero final items with same-length true items, and a signed annex with a nonzero payload byte plus two failing pairs. | [FND-366625](https://shrincs.review/findings/FND-366625/) · [FND-369184](https://shrincs.review/findings/FND-369184/) |
| `test/functional/feature_tapscript_c2.py` | Add OP_NUMEQUAL cases for 01 vs 0100, 01 vs 02, and the minimal-data rejection (checked through relay policy), plus two empty-key OP_CHECKSIGADD cases. | [FND-369673](https://shrincs.review/findings/FND-369673/) · [FND-369686](https://shrincs.review/findings/FND-369686/) |
| `test/functional/feature_tapscript_c2.py` | Add a P2TR 0xc2 leaf mixing a secp256k1 OP_CHECKSIG and a SHRINCS OP_CHECKSIGADD, with reversed-order and empty-signature variants; fund more outputs for the new spends. | [FND-371160](https://shrincs.review/findings/FND-371160/) |