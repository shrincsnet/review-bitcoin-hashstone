# Changes and sources — Write script asset dumps atomically so an interrupted run does not erase earlier vectors

Change AssetDump.write to serialize to memory (or a temporary file in the same directory) and then replace the destination in one step. This keeps previously accumulated vectors intact if a dump is interrupted.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/script_assets.py` | AssetDump.write now serializes the combined array to a string first, writes it to a temp file in the destination directory, fsyncs, and os.replace()s it over the destination, removing the temp file on any error. | [FND-289181](https://shrincs.review/findings/FND-289181/) |
| `test/functional/test_framework/script_assets_selftest.py` | New standalone unittest checking that appending works, that a missing file is created, and that a serialization error leaves the original file untouched with no stray temp file. | [FND-289181](https://shrincs.review/findings/FND-289181/) |