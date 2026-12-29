# Reproduction — Report the failing row when pq_script_assets decoding fails

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/pq_script_assets_tests.cpp:81-99` (`row loop reads comment, decodes tx/prevouts/index, comment first used in check message`) — FND-291087
- `src/test/data/pq_script_assets.json:1-7490` (`168 rows, each with a distinct comment`) — FND-291087

## Suggested fix for FND-291087

Attach the comment, and ideally the row number, to the whole row
body before decoding starts, for example with the test framework's
context mechanism, so decoding failures report it too.
