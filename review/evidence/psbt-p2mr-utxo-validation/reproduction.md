# Reproduction — Validate witness_utxo against non_witness_utxo for P2MR PSBT inputs

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/sign.cpp`
- `src/test/psbt_tests.cpp`

## Cited source locations

- `src/script/solver.cpp:170-173` (`Solver (TxoutType::WITNESS_V2_P2MR)`) — FND-272118
- `src/script/sign.cpp:654-666` (`SignStep (WITNESS_V2_P2MR case)`) — FND-272118
- `src/script/sign.cpp:805-816` (`ProduceSignature (witness flag omitted for WITNESS_V2_P2MR)`) — FND-272118
- `src/psbt.cpp:267-283` (`PSBTInput::GetUTXO`) — FND-272118
- `src/psbt.cpp:724-758` (`SignPSBTInput (witness_utxo update gated on sigdata.witness)`) — FND-272118
- `src/psbt.cpp:760-795` (`RemoveUnnecessaryTransactions`) — FND-272118
- `src/rpc/rawtransaction.cpp:155-231` (`ProcessPSBT`) — FND-272118
- `src/script/interpreter.cpp:1602-1688` (`SignatureHashSchnorr`) — FND-272118

## Suggested fix for FND-272118

Include `TxoutType::WITNESS_V2_P2MR` alongside `WITNESS_V1_TAPROOT` in `ProduceSignature` (`src/script/sign.cpp`, line 805), and verify in `RemoveUnnecessaryTransactions` that `witness_utxo` matches `non_witness_utxo->vout[prev_out]` before clearing `non_witness_utxo`.
