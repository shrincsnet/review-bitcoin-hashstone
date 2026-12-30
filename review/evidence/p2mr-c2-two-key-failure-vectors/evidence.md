# Recorded evidence — Add failure vectors for two-key P2MR 0xc2 leaves

Question: Should two-key P2MR 0xc2 leaves have failure vectors for swapped, empty, and invalid second signatures, as P2MR 0xc0 and Taproot 0xc2 already do?

## FND-342214 — Two-key P2MR 0xc2 rows in pq_script_assets.json omit swapped, empty, or invalid second-signature failures

- Severity: **informational** · Reviews: 2
- Full record: [FND-342214](https://shrincs.review/findings/FND-342214/)

All three two-key P2MR 0xc2 leaves in pq_script_assets.json (rows 103, 109, 110) and feature_p2mr.py are positive-only successes. No row tests swapped signatures or an invalid or empty second signature in a two-key P2MR 0xc2 leaf, unlike P2MR 0xc0 (rows 97-99) and Taproot 0xc2 (rows 43-45).

### What is happening

In `bitcoin-hashstone/bitcoin`, all three two-key P2MR `0xc2` leaves in `src/test/data/pq_script_assets.json` — rows 103 (`p2mr/shrincs2`), 109 (`p2mr/p521leaf`), and 110 (`p2mr/p521nofn`) — and in `test/functional/feature_p2mr.py` (lines 313-315, 349-370) are positive-only successes. No row tests swapped signatures, an empty second signature, or an invalid second signature in a two-key P2MR `0xc2` leaf.

### Why it matters

The interpreter itself evaluates both signature checks properly, so no consensus defect exists today. However, an implementation that mis-indexes the witness stack, reuses the first signature's verdict or `key_version`, or skips the second check on a two-key P2MR `0xc2` leaf still passes every two-key P2MR `0xc2` vector and functional test.
