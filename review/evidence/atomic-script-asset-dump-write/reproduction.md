# Reproduction — Write script asset dumps atomically so an interrupted run does not erase earlier vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/test_framework/script_assets.py`
- `test/functional/test_framework/script_assets_selftest.py`

## Cited source locations

- `test/functional/test_framework/script_assets.py:24-66` — FND-289181
- `test/functional/feature_tapscript_c2.py:138-139` — FND-289181
- `test/functional/feature_p2mr.py:114-115` — FND-289181
- `test/functional/feature_p521_tapscript.py:160-161` — FND-289181
- `test/functional/feature_tapscript_c2.py:486` — FND-289181

## Suggested fix for FND-289181

Write the combined array to a temporary file in the same directory, flush and close it, then atomically replace the destination. At minimum, only open the destination after the complete output has been serialized and is ready to write.
