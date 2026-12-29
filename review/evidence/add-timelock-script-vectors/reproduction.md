# Reproduction — Add CLTV/CSV and amount-binding vectors for 0xc2 and P2MR leaves

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` — FND-328675
- `src/test/pq_script_assets_tests.cpp:69-110` — FND-328675

## Suggested fix for FND-328675

Add rows that sign with a non-zero lock time and sequence and a distinct amount, with failure twins that change exactly one of these after signing, and leaf scripts that run OP_CHECKLOCKTIMEVERIFY and OP_CHECKSEQUENCEVERIFY in a 0xc2 leaf and a P2MR leaf, each with a satisfied and an unsatisfied case.
