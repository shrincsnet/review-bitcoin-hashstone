# Recorded evidence — Regenerate P-521 Schnorr vector JSON to include all 23 CSV rows

Question: Should src/test/data/p521_schnorr_vectors.json be regenerated so the C++ test runs all 23 published vectors instead of 19?

## FND-186062 — P-521 Schnorr vector JSON omits the last four negative rows of the draft CSV

- Severity: **informational** · Reviews: 3
- Full record: [FND-186062](https://shrincs.review/findings/FND-186062/)

At bitcoin-hashstone/bitcoin b469e9c9 p521_schnorr_vectors.json has 19 rows matching CSV rows 0-18 only; gen_vectors.py and test-vectors.csv at bips 621d3bb8 have 23, adding a 67-byte SEC1 key, 133-byte signature, x = p with parity bit, and s = 0. p521_tests.cpp asserts rows == 19.

### What is happening

CSV rows 19-22 (lines 21-24) are absent from p521_schnorr_vectors.json, which
matches rows 0-18. The test reads that JSON and checks against 19, so it never
runs the last four negatives. The 67-byte key and the 133-byte signature are
separately constructed for each valid row, but x = p with the parity bit set
and s = 0 are not reconstructed anywhere in the test.

### Why it matters

It is a test-vector coverage gap, not a runtime defect: a stale fixture passes
while two rejection boundaries go unchecked in the shared-vector test, leaving
them judged only by the library.
