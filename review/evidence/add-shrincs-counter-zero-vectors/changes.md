# Changes and sources — Add valid SHRINCS signature vectors with WOTS+C counter 0

No passing vector uses counter 0, so a verifier that refuses it would pass every shared test even though roughly 1 in 66 honest signatures has it. Add a passing entry to each vector file.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a test that restores the altered last byte of the depth-255 row to get a valid SHRINCS spend with WOTS+C counter 0 and requires it to verify. | [FND-366617](https://shrincs.review/findings/FND-366617/) |