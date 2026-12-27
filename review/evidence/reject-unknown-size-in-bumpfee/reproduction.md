# Reproduction — Reject unknown signed size before bumpfee fee-rate check

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/wallet/feebumper.cpp`

## Cited source locations

- `src/wallet/feebumper.cpp:288-303` (`CreateRateBumpTransaction passes maxTxSize unchecked to CheckFeeRate`) — FND-197397
- `src/wallet/feebumper.cpp:61-124` (`CheckFeeRate GetFee(maxTxSize) at L89 and L94, GetRequiredFee at L102`) — FND-197397
- `src/wallet/spend.cpp:145-192` (`CalculateMaximumSignedTxSize returns TxSize{-1,-1} for unsolvable inputs`) — FND-197397

## Suggested fix for FND-197397

Reject a negative size estimate before the fee-rate check, returning
the same not-solvable error transaction creation already returns, or
skip the pre-check and let transaction creation report it. A wallet
test bumping a transaction with an unsolvable imported input and an
explicit fee rate would cover it.
