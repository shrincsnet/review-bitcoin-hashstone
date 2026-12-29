# Changes and sources — Fill 0xc2 BIP test-vector gaps for key sizes, empty signatures, OP_EQUAL and P2MR control blocks

The 0xc2 vectors do not pin several rules in the spec: empty-key before empty-signature ordering, unknown-key size boundaries 1-31, failed SHRINCS signatures before OP_NOT, empty-sig CHECKSIGVERIFY on 32-byte keys, P2MR control-byte and depth rules, and the bytes OP_EQUAL pushes. Add the missing vectors and fix five misleading comments.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds empty-key OP_NOT, 1/16/31-byte unknown keys, wrong-signature OP_NOT spends, 32-byte empty-signature OP_CHECKSIGVERIFY and OP_EQUAL result checks, and qualifies the unknown-key message with 'non-empty'. | [FND-187145](https://shrincs.review/findings/FND-187145/) · [FND-300297](https://shrincs.review/findings/FND-300297/) · [FND-302702](https://shrincs.review/findings/FND-302702/) · [FND-308666](https://shrincs.review/findings/FND-308666/) · [FND-308297](https://shrincs.review/findings/FND-308297/) · [FND-189181](https://shrincs.review/findings/FND-189181/) |