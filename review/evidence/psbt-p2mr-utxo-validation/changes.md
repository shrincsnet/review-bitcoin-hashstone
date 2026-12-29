# Changes and sources — Validate witness_utxo against non_witness_utxo for P2MR PSBT inputs

SignPSBTInput only replaces a mismatched witness_utxo from non_witness_utxo for Taproot. For P2MR the verified non_witness_utxo can be dropped while an unverified witness_utxo is kept. The fix adds P2MR to that path and checks consistency before clearing.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sign.cpp` | ProduceSignature now sets the witness flag for P2MR outputs as it does for Taproot, so PSBT signing handles their UTXO data as witness data. | [FND-272118](https://shrincs.review/findings/FND-272118/) |
| `src/test/psbt_tests.cpp` | Adds a regression test checking that ProduceSignature flags a P2MR output as a witness spend. | [FND-272118](https://shrincs.review/findings/FND-272118/) |