# Reproduction — Validate existing asset dump file before opening it for writing

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/test_framework/script_assets.py`
- `test/functional/test_framework/script_assets_selftest.py`

## Cited source locations

- `test/functional/test_framework/script_assets.py:55-66` (`AssetDump.write: json.load, then open w, then existing + self.entries`) — FND-200398
- `test/functional/feature_tapscript_c2.py:486` (`self.dump.write() as the last statement of the test`) — FND-200398

## Suggested fix for FND-200398

Build the combined list, and reject anything that is not an array with a clear message, before opening the path for writing. Writing to a temporary file and renaming it would also work.
