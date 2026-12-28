# Recorded evidence — Validate the JSON input index in pq_script_assets_tests before indexing

Question: Should pq_script_assets_tests.cpp fail cleanly when a vector's input index is negative or past the last input instead of indexing out of bounds?

## FND-187245 — Unchecked JSON test index reaches mtx.vin[] without a bounds check in pq_script_assets_tests.cpp

- Severity: **informational** · Reviews: 4
- Full record: [FND-187245](https://shrincs.review/findings/FND-187245/)

pq_script_assets_tests.cpp casts the JSON index to size_t with no range check before Verify indexes mtx.vin[idx] and prevouts[idx]. A negative or out-of-range index is undefined behaviour; all 168 committed rows are in range (index 0 or 1 on one- or two-input transactions).

### What is happening

Nothing checks that the index lies in [0, mtx.vin.size()). A negative JSON
integer becomes a huge size_t, and an index at or past the input count
addresses memory outside the vectors, which is undefined behaviour instead of
a test failure.

### Why it matters

Only as a test-harness robustness defect: the 168 committed rows all use index
0 or 1 on one- or two-input transactions, so no shipped row triggers it. A
later or edited row, including one dumped through Python's negative indexing,
would corrupt or crash the run rather than fail cleanly.
