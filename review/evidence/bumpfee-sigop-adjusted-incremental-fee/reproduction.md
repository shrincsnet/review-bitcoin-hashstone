# Reproduction — Charge incremental relay fee on sigop-adjusted size in bumpfee CheckFeeRate

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/wallet/feebumper.cpp`

## Cited source locations

- `src/wallet/feebumper.cpp:89-100` (`CheckFeeRate: new_total_fee, incrementalRelayFee and minTotalFee on maxTxSize`) — FND-291795
- `src/wallet/feebumper.cpp:127-152` (`EstimateFeeRate`) — FND-291795
- `src/wallet/feebumper.cpp:288-306` (`CreateRateBumpTransaction: fee_rate path and automatic path`) — FND-291795
- `src/wallet/feebumper.cpp:363-392` (`feebumper::CommitTransaction and MarkReplaced call`) — FND-291795
- `src/policy/policy.h:44-52` (`MAX_STANDARD_TX_SIGOPS_COST, DEFAULT_INCREMENTAL_RELAY_FEE, DEFAULT_BYTES_PER_SIGOP, DEFAULT_PERMIT_`) — FND-291795
- `src/policy/policy.h:177-186` (`GetVirtualTransactionSize overloads and GetSigOpsAdjustedWeight`) — FND-291795
- `src/policy/policy.cpp:403-416` (`GetSigOpsAdjustedWeight and GetVirtualTransactionSize`) — FND-291795
- `src/txmempool.cpp:1065-1067` (`CTxMemPool::ChangeSet::StageAddition: sigop-adjusted weight`) — FND-291795
- `src/validation.cpp:897-921` (`MemPoolAccept::PreChecks: nSigOpsCost and ws.m_vsize`) — FND-291795
- `src/validation.cpp:990-1002` (`MemPoolAccept::ReplacementChecks: PaysForRBF call`) — FND-291795
- `src/consensus/tx_verify.cpp:118-168` (`GetLegacySigOpCount and GetTransactionSigOpCost`) — FND-291795
- `src/script/interpreter.cpp:2385-2400` (`WitnessSigOps: only witness version 0 is counted`) — FND-291795
- `src/addresstype.cpp:103-107` (`ExtractDestination: MULTISIG becomes CNoDestination(scriptPubKey)`) — FND-291795

## Suggested fix for FND-291795

In CheckFeeRate, charge the incremental relay fee on the replacement's sigop-adjusted size. Do not adjust only the starting rate in EstimateFeeRate: the new fee is priced on the size without sigops, so it could then fall below the old fee.
