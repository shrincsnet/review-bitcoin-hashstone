# Changes and sources — Reject out-of-range input indices in AssetDump.add

AssetDump.add has no explicit bounds check, so negative indices within range wrap around and are written to the JSON dump as negative indices. Adding an explicit check makes the test framework fail loudly rather than produce misleading asset vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/script_assets.py` | AssetDump.add now raises ValueError for non-int, boolean, negative or out-of-range indices instead of letting Python list wrap-around record them. | [FND-343167](https://shrincs.review/findings/FND-343167/) |
| `test/functional/test_framework/test_script_assets.py` | New unit test checks that valid indices are recorded and that negative, too-large, mismatched-length and non-int indices raise ValueError. | [FND-343167](https://shrincs.review/findings/FND-343167/) |