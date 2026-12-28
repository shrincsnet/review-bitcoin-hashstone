# Changes and sources — Regenerate P-521 Schnorr vector JSON to include all 23 CSV rows

The JSON fixture used by p521_tests.cpp has 19 rows, while the draft CSV and generator have 23. The last four negative rows are never run in the node's test. Regenerate the JSON and update the row-count assertion.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/p521_schnorr_vectors.json` | Appends the four missing negative rows: a 67-byte SEC1 key, a 133-byte signature, a key with x = p and the parity bit set, and a signature with s = 0. | [FND-186062](https://shrincs.review/findings/FND-186062/) |
| `src/test/p521_tests.cpp` | Updates the expected row count to 23 and the 32-byte-message count to 20 so the shared vectors are fully exercised. The valid count stays at 5. | [FND-186062](https://shrincs.review/findings/FND-186062/) |