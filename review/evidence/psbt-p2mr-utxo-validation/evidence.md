# Recorded evidence — Validate witness_utxo against non_witness_utxo for P2MR PSBT inputs

Question: Should ProduceSignature treat WITNESS_V2_P2MR like Taproot, so that a mismatched witness_utxo is overwritten from non_witness_utxo and RemoveUnnecessaryTransactions does not drop the authentic data?

## FND-272118 — ProcessPSBT drops authentic non_witness_utxo while keeping unverified witness_utxo on P2MR

- Severity: **low** · Reviews: 3
- Full record: [FND-272118](https://shrincs.review/findings/FND-272118/)

In bitcoin-hashstone/bitcoin, ProduceSignature omits WITNESS_V2_P2MR, so SignPSBTInput never overwrites an incoming mismatched witness_utxo from non_witness_utxo as it does for Taproot; RemoveUnnecessaryTransactions then drops non_witness_utxo unchecked.

### What is happening

This finding concerns P2MR PSBT handling in `bitcoin-hashstone/bitcoin` rather than the SHRINCS signature algorithm itself. The P2MR implementation classifies 32-byte witness v2 outputs as `TxoutType::WITNESS_V2_P2MR` (`src/script/solver.cpp`, lines 170-173) and returns `false` from `SignStep` (`src/script/sign.cpp`, lines 663-665), but omits `WITNESS_V2_P2MR` from `ProduceSignature` (lines 805-813). Thus `sigdata.witness` stays `false`, `SignPSBTInput` skips overwriting an incoming mismatched `witness_utxo`, and `RemoveUnnecessaryTransactions` deletes the authentic `non_witness_utxo` unchecked whenever all inputs have witness version 1 or higher without `SIGHASH_ANYONECANPAY`.

### Why it matters

P2MR sighashes commit to all spent amounts and scriptPubKeys (`src/script/interpreter.cpp`, lines 1602-1688), so a signer misled by a wrong `witness_utxo` produces an invalid signature rather than a valid unauthorized spend. Still, `ProcessPSBT` silently drops authentic UTXO data while keeping unverified data, desynchronizes mixed Taproot and P2MR PSBTs (potentially wasting a one-time stateful signature without counter reuse), and distorts downstream fee calculations.
