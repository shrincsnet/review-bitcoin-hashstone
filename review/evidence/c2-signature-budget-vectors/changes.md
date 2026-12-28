# Changes and sources — Add 0xc2 vectors for signature reuse, budget boundaries and hash-type sizes

The 0xc2 vectors never check one SHRINCS signature twice, never end a budget test in OP_CHECKSIGADD, and omit a few signature-size and hash-type combinations. An implementation with the wrong charge or boundary check would pass every current vector. Add the missing rows to both vector files and the functional tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add leaves and spends for repeated SHRINCS checks, OP_CHECKSIGADD exact-budget pass/fail pairs, the 549-byte 0xfe signature and 65-byte explicit hash types under 32-byte keys, with matching rejection cases. | [FND-192550](https://shrincs.review/findings/FND-192550/) · [FND-194798](https://shrincs.review/findings/FND-194798/) · [FND-194428](https://shrincs.review/findings/FND-194428/) · [FND-194715](https://shrincs.review/findings/FND-194715/) |