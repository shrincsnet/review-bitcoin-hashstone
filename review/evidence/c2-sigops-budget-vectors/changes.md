# Changes and sources — Add 0xc2 sigops-budget boundary vectors for 50-unit and 750-unit charges

Existing exact-budget pairs cover only the 160, 750 and 201 charges. No vector ends on a 50-unit charge or gives a non-48-byte key a 0xff-led signature. This PR adds those rows.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds exact-budget pass and one-short fail checks for the 50-unit charge and for the 750-unit charge by key size, so a charge keyed on the first signature byte is caught. | [FND-191011](https://shrincs.review/findings/FND-191011/) · [FND-192321](https://shrincs.review/findings/FND-192321/) |