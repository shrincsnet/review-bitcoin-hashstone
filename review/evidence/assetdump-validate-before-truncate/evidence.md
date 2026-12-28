# Recorded evidence — Validate existing asset dump file before opening it for writing

Question: Should AssetDump.write check that the existing --dumpassets file holds a JSON array before it opens the file for writing and truncates it?

## FND-200398 — AssetDump.write empties the --dumpassets file when it already holds non-array JSON

- Severity: **informational** · Reviews: 3
- Full record: [FND-200398](https://shrincs.review/findings/FND-200398/)

script_assets.py L58-66 opens the output path for writing before building existing + entries, so a file holding valid non-array JSON is truncated to 0 bytes and a TypeError follows. Empty or invalid JSON fails earlier and leaves the file intact.

### What is happening

This concerns the test helper in the Hashstone Bitcoin Core branch, not SHRINCS itself. The file is opened for writing, which empties it, before the list of old plus new entries is built. If the existing file holds valid JSON that is not an array, such as an object, the addition fails with a TypeError after the file has already been emptied, so its earlier content is lost. An empty or malformed file fails earlier, when it is read, and stays unchanged.

### Why it matters

Only slightly. The committed vector file is an array. The loss needs a hand-edited file or a wrong path passed to the dump option. After the loss, every later run fails on the now-empty file until it is deleted by hand.
