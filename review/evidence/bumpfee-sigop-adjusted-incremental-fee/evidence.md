# Recorded evidence — Charge incremental relay fee on sigop-adjusted size in bumpfee CheckFeeRate

Question: Should CheckFeeRate charge the incremental relay fee on the replacement's sigop-adjusted size, so the wallet does not accept a bump the mempool will refuse?

## FND-291795 — CheckFeeRate sizes the incremental relay fee without sigops, so the node can refuse the bumped transaction

- Severity: **low** · Reviews: 3
- Full record: [FND-291795](https://shrincs.review/findings/FND-291795/)

bumpfee with a fee_rate checks the added fee against the size without sigops; the mempool charges it on the sigop-adjusted size. With one bare multisig output a small bump passes the wallet check and is then refused. The automatic path uses the same size but has enough margin at default settings.

### What is happening

This is about wallet code that bitcoin-hashstone/bitcoin inherits from Bitcoin Core, not about SHRINCS. A bare multisig output makes the two sizes differ: with one 1-of-3 output they are 224 and 405 vbytes. A fee_rate slightly above the old one then passes CheckFeeRate, but the same node's mempool refuses the replacement because the fee increase is too small.

Without a fee_rate, EstimateFeeRate also leaves out sigops. It adds 5 sat/vB, which was enough for every standard bare multisig transaction I modelled at default settings.

### Why it matters

Only slightly. bumpfee returns a new txid and no error, and marks the original as bumped, although the replacement never entered the mempool. In the example the fee is 14 sat short. No coins are at risk, and SHRINCS spends add no sigop cost.
