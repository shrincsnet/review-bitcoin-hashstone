# Reproduction — Add failure vectors for two-key P2MR 0xc2 leaves

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:3151-3165` (`row 103 p2mr/shrincs2 success-only 2-of-2`) — FND-342214
- `src/test/data/pq_script_assets.json:3281-3315` (`rows 109-110 p2mr/p521leaf and p2mr/p521nofn success-only 2-of-2`) — FND-342214
- `test/functional/feature_p2mr.py:305-370` (`shrincs_keys and p521_keys two-key P2MR 0xc2 attempts`) — FND-342214
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript`) — FND-342214

## Suggested fix for FND-342214

Add failure vectors to `src/test/data/pq_script_assets.json` and `test/functional/feature_p2mr.py` for `p2mr/p521leaf`, `p2mr/p521nofn`, and `p2mr/shrincs2` covering swapped signature order, an empty second signature, and an invalid non-empty second signature (including a signature computed over the wrong `key_version`).
