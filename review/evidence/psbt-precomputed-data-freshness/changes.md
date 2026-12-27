# Changes and sources — Use current precomputed data when verifying and estimating PSBT inputs

analyzepsbt drops vsize and feerate for finalized 0xc2 inputs that carry only witness_utxo, because the estimation call is not given the precomputed data. Wallet FillPSBT also verifies with a cache built before external signers and UTXO removal ran. The fix passes or rebuilds the cache from the current PSBT at each step, with tests for both cases.

| File | Reason | Findings |
| --- | --- | --- |
| `src/node/psbt.cpp` | Skip re-signing inputs already verified as final during size estimation so finalized inputs with only witness_utxo still yield vsize and feerate. | [FND-187690](https://shrincs.review/findings/FND-187690/) |