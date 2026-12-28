# Changes and sources — Validate existing asset dump file before opening it for writing

AssetDump.write opens the output path in write mode before it builds the combined list of old and new entries. If the file holds valid JSON that is not an array, the file is emptied and a TypeError follows. The fix builds and validates the list first, then writes it safely.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/script_assets.py` | write() now rejects a non-array existing file with a clear error before touching it, builds the combined list in memory, and writes through a temporary file renamed over the target. | [FND-200398](https://shrincs.review/findings/FND-200398/) |
| `test/functional/test_framework/script_assets_selftest.py` | New small self-test covering a missing file, an array file, an object file, an empty file and an invalid JSON file; the last three must stay byte-for-byte unchanged. | [FND-200398](https://shrincs.review/findings/FND-200398/) |