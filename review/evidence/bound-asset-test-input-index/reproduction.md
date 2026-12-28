# Reproduction — Validate the JSON input index in pq_script_assets_tests before indexing

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`
- `src/test/script_assets_tests.cpp`

## Cited source locations

- `src/test/pq_script_assets_tests.cpp:91-92` (`BOOST_REQUIRE_EQUAL(prevouts.size(), mtx.vin.size()) then unchecked static_cast<size_t>(test["index"`) — FND-187245
- `src/test/pq_script_assets_tests.cpp:49-63` (`Verify helper indexing mtx.vin[idx], prevouts[idx] and tx.vin[idx] with idx`) — FND-187245
- `src/test/data/pq_script_assets.json` (`168 rows; index is 0 (166 rows, 1 input) or 1 (2 rows, 2 inputs); no out-of-range index`) — FND-187245
- `test/functional/test_framework/script_assets.py:31-45` (`AssetDump.add writes the caller's index and indexes Python lists with it, without a range assertion`) — FND-187245
- `bip-tapscript-c2/test-vectors.json` (`200 rows; index 0 (198 rows) or 1 (2 rows); no out-of-range index`) — FND-187245

## Suggested fix for FND-187245

Check the signed value is non-negative and below the input count before the
cast and indexing, for example BOOST_REQUIRE_LT(idx, mtx.vin.size()), and apply
the same guard to the older script-assets test that shares the pattern.
