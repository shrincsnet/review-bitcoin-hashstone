# Changes and sources — Add a WINDOW_G guard to the generated secp521r1 precomputed ecmult table

precompute_ecmult.c emits fixed [2048] arrays without checking WINDOW_G, so other window sizes fail to compile or read out of bounds. Emit a #error guard and size the arrays from ECMULT_TABLE_SIZE.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/precompute_ecmult.c` | Generator now emits a WINDOW_G #error guard and symbolic ECMULT_TABLE_SIZE_G array dimensions, matching the comb table generator. | [FND-327630](https://shrincs.review/findings/FND-327630/) |
| `src/secp521r1/p521/src/precomputed_ecmult.c` | Committed table updated to match the new generator output: guard for WINDOW_G=13 and symbolic array sizes instead of 2048. | [FND-327630](https://shrincs.review/findings/FND-327630/) |