# Reproduction — Document and refresh cross-check coverage against the current pq_script_assets.json

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `contrib/hashstone-vectors/COVERAGE.md`

## Cited source locations

- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1-10` (`summary shared 153`) — FND-355246
- `contrib/hashstone-vectors/compare.py:15-24` (`pinned fixture digest for the 153-case set`) — FND-355246
- `src/test/data/pq_script_assets.json:2737-2737` (`c2/c4 leaf version 0xc4 row`) — FND-355246
- `src/test/data/pq_script_assets.json:2856-2856` (`p2mr/future leaf version 0xc4 row`) — FND-355246
- `src/test/data/pq_script_assets.json:3173-3194` (`p2mr/c2_drop rows`) — FND-355246

## Suggested fix for FND-355246

Re-run the cross-check against the current 168-row file and record the new shared total, or state plainly in the readme which row groups of the current file the recorded 153 cases do not cover.
