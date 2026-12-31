# Recorded evidence — Add valid SHRINCS signature vectors with WOTS+C counter 0

Question: Should the shared vectors include a valid SHRINCS spend with WOTS+C counter 0?

## FND-366617 — No valid signature in the shared SHRINCS vectors has WOTS+C counter 0, so refusing counter 0 goes unnoticed

- Severity: **informational** · Reviews: 2
- Full record: [FND-366617](https://shrincs.review/findings/FND-366617/)

No passing spend in pq_script_assets.json has WOTS+C counter 0 (14 valid stateful signatures, counters 17 to 281), nor does any valid entry of shrincs_vectors.json (1 to 207). A verifier that refuses counter 0 passes both files, yet about 1 in 66 honest signatures has it.

### What is happening

This concerns the fork's shared test data, not SHRINCS itself. In `pq_script_assets.json`, no spend that must pass has counter 0. The only signature with counter 0 is in row 11, which must fail because its last byte was altered. No valid signature in `shrincs_vectors.json` has counter 0 either. A verifier that wrongly refuses counter 0 therefore gives the expected answer for every entry in both files.

### Why it matters

The fork's verifier is correct. The gap affects other implementations that test only against these files. About 1 in 66 honest signatures has counter 0, so a verifier with this mistake would soon disagree with the fork about a valid spend. A later unit test in the fork, for the signature cache, does verify a signature with counter 0, but it is C++ code and not part of the shared files.
