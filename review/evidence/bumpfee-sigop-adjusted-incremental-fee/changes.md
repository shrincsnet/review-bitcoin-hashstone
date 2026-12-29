# Changes and sources — Charge incremental relay fee on sigop-adjusted size in bumpfee CheckFeeRate

The wallet prices the incremental relay fee on the size without sigops, while the mempool uses the sigop-adjusted size. A small bump on a transaction with a bare multisig output passes the wallet check and is then rejected. This PR aligns the wallet check with the mempool.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/feebumper.cpp` | Compute the minimum fee increase from the replacement's sigop-adjusted size so the wallet rejects bumps the mempool would refuse. | [FND-291795](https://shrincs.review/findings/FND-291795/) |