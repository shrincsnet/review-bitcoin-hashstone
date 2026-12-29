# Reproduction — Correct the -blockmaxweight option name in policy.h comment

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/policy/policy.h`

## Cited source locations

- `src/policy/policy.h:24-25` (`DEFAULT_BLOCK_MAX_WEIGHT`) — FND-296585
- `src/consensus/consensus.h:15` (`MAX_BLOCK_WEIGHT`) — FND-296585
- `src/node/miner.cpp:100-111` (`BlockAssembler::BlockAssembler`) — FND-296585
- `src/chainparamsbase.cpp:17-29` (`SetupChainParamsBaseOptions`) — FND-296585

## Suggested fix for FND-296585

Change the name in the comment to `-blockmaxweight`. State that the limit defaults to 4,000,000 weight units when the caller and the node configuration both leave it unset.
