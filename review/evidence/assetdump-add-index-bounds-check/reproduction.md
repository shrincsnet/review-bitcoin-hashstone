# Reproduction — Reject out-of-range input indices in AssetDump.add

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/test_framework/script_assets.py`
- `test/functional/test_framework/test_script_assets.py`

## Cited source locations

- `test/functional/test_framework/script_assets.py:31-53` (`AssetDump.add`) — FND-343167
- `src/test/pq_script_assets_tests.cpp:49-98` (`pq_script_assets consumer reading test["index"]`) — FND-343167
- `src/test/data/pq_script_assets.json` (`Committed 168-row shared script-assets fixture`) — FND-343167

## Suggested fix for FND-343167

At the start of `AssetDump.add`, reject indices outside `0 <= index < min(len(tx.vin), len(tx.wit.vtxinwit))` by raising `ValueError` before indexing (with optional hardening to also reject booleans and non-integers).
