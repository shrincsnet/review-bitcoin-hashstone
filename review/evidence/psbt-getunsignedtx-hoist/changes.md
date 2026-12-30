# Changes and sources — Build the unsigned transaction once per PSBT loop

SignPSBTInput, PSBTInputSignedAndVerified and UpdatePSBTOutput rebuild the full transaction for each item, making FinalizePSBT and AnalyzePSBT quadratic (4 s and 7.6 s on a 12,000-input PSBT versus 3.7 ms to decode). Hoist one const transaction per loop and pass it by reference.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Reserve vin/vout in GetUnsignedTx, let SignPSBTInput reuse the unsigned tx it already built instead of rebuilding it in PSBTInputSignedAndVerified, and have UpdatePSBTOutput read the output directly from the PSBT instead of rebuilding the whole transaction. | [FND-324685](https://shrincs.review/findings/FND-324685/) |