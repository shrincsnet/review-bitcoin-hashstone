# Recorded evidence — Reject out-of-range input indices in AssetDump.add

Question: Should AssetDump.add reject negative or out-of-range input indices instead of letting Python list wrap-around silently record them?

## FND-343167 — AssetDump.add silently records negative input indices via Python list wrap-around

- Severity: **informational** · Reviews: 3
- Full record: [FND-343167](https://shrincs.review/findings/FND-343167/)

AssetDump.add in script_assets.py has no bounds check on index. Too-large or too-negative indices raise IndexError, but negative indices in [-min(len(vin), len(vtxinwit)), -1] silently wrap around, copy witness and scriptSig counted from the list end, and write the negative index to JSON.

### What is happening

This concerns the Hashstone test-vector helper, not consensus code. Positive indices at or beyond list length and overly negative indices raise Python's `IndexError`, but whenever both `tx.vin` and `tx.wit.vtxinwit` are non-empty, any negative index from `-min(len(tx.vin), len(tx.wit.vtxinwit))` through `-1` silently wraps around in Python. `AssetDump.add` copies a witness and script signature counted from the end of each list while recording the negative integer verbatim in JSON. If witness and input list lengths differ, `-1` even splices fields from different input positions.

### Why it matters

A consumer uses `"index"` to select the input and spent output. A recorded `-1` cannot name the input whose witness was copied, and unsigned casts in C++ wrap `-1` to the maximum size value, which can cause an out-of-bounds access in C++ vector consumers (not executed here). Current callers pass literal `0` or `1` and all 168 committed rows use index `0` or `1` (none is negative), so impact is limited to future test writers computing indices dynamically.
