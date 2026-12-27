# Recorded evidence — Use current precomputed data when verifying and estimating PSBT inputs

Question: Should PSBT verification and size estimation reuse precomputed transaction data only while it still matches the current PSBT contents?

## FND-187690 — analyzepsbt omits vsize and feerate for finalized 0xc2 inputs carrying only witness_utxo

- Severity: **low** · Reviews: 4
- Full record: [FND-187690](https://shrincs.review/findings/FND-187690/)

At hashstone b469e9c9, AnalyzePSBT verifies finalized 0xc2 inputs with txdata, then estimates with nullptr. The missing-data FAIL path returns INCOMPLETE for signature-bearing P-521 or SHRINCS inputs with only witness_utxo, so the RPC reports is_final but omits both estimates.

### What is happening

This finding is about the `bitcoin-hashstone` Bitcoin integration, not the SHRINCS scheme itself. For a finalized signature-bearing Taproot or P2MR 0xc2 input carrying only `witness_utxo`, the second call selects `MissingDataBehavior::FAIL`. The P-521 or SHRINCS checker returns false without dereferencing the null pointer, and the size call returns `INCOMPLETE`.

### Why it matters

The first pass reports the same input as final, yet `analyzepsbt` omits `estimated_vsize` and `estimated_feerate`. An otherwise equivalent input also carrying `non_witness_utxo` avoids that return and retains the estimates. Transaction validity and signature verification are unaffected; the inconsistency concerns advisory RPC output.

## FND-195747 — Wallet PSBT verification reuses stale precomputed data after signer or UTXO mutation

- Severity: **low** · Reviews: 3
- Full record: [FND-195747](https://shrincs.review/findings/FND-195747/)

Wallet FillPSBT precomputes txdata, then runs signing managers (an external signer may replace the PSBT) and RemoveUnnecessaryTransactions (may clear non-witness UTXO), and finally verifies with the stale txdata; the 0xc2 digest is a hybrid.

### What is happening

This is an implementation defect, not a defect in the signature scheme. In the wallet fill path, the cache is built before signing managers and removal run, yet the same cache is used for final verification. An external signing manager can replace the PSBT, changing unsigned fields and UTXOs; removal can clear the non-witness UTXO, changing which UTXO verification reads when the two UTXO fields differ. Verification combines live fields or UTXO with stale commitments, producing a hybrid digest matching neither the original nor final consistent state.

### Why it matters

A crafted PSBT with differing UTXO fields, or one returned changed by an external signer, can be reported complete under that hybrid digest although no consistent precomputation accepts it. The wallet process call then fails its fresh extraction check, returning an internal error instead of a clean incomplete result; no invalid transaction is broadcast by that path.
