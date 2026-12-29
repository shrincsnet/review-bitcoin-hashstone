# Changes and sources — Add stack, cleanstack and P2SH-wrapped witness v2 vectors to pq_script_assets

The shared vectors can be passed by implementations that skip the cleanstack check for leaf 0xc2, mishandle the initial-stack size check, mishandle large elements in stack opcodes, or wrongly treat P2SH-wrapped witness v2 programs. Add vectors that distinguish each case.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a P2SH-wrapped witness v2 spend test (non-empty scriptSig, P2SH prevout), which none of the shared JSON vectors cover. | [FND-286646](https://shrincs.review/findings/FND-286646/) |