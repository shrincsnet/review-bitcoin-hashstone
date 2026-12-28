# Recorded evidence — Add budget-boundary vectors for leaf 0xc2 charges

Question: Should the vectors pin the exact validation-budget charge for 32-byte keys, OP_CHECKSIGADD and empty signatures on 48-byte keys in leaf 0xc2?

## FND-190045 — pq_script_assets.json does not pin the leaf 0xc2 charges for 32-byte keys, OP_CHECKSIGADD or empty signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-190045](https://shrincs.review/findings/FND-190045/)

The code charges correctly. But all 168 entries of pq_script_assets.json still pass if a 32-byte key in leaf 0xc2 costs 49 or 51, OP_CHECKSIGADD costs nothing, or an empty signature on a 48-byte key costs 160. The fuzz targets in script_interpreter.cpp and script_flags.cpp do not check charges.

### What is happening

This is about the leaf 0xc2 changes to Bitcoin Core, not about SHRINCS itself. The code is right, but the test spends do not check all of it. All 168 still give their recorded result if a 32-byte key in leaf 0xc2 costs 49 or 51, if `OP_CHECKSIGADD` costs nothing there, or if an empty signature on a 48-byte key costs 160. The fuzz targets in `script_interpreter.cpp` and `script_flags.cpp` do not check costs.

### Why it matters

No node behaves wrongly today. But another implementation, or a later edit, could make one of these mistakes, pass all these spends, and then disagree with other nodes about a spend whose budget is nearly used up.
