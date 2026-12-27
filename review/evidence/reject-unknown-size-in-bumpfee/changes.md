# Changes and sources — Reject unknown signed size before bumpfee fee-rate check

When the wallet cannot size a signed input it returns -1. bumpfee with a fee rate feeds that into its fee-rate check, which aborts in assertion builds and reports a misleading error in release builds. Return the same not-solvable error that transaction creation uses.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/feebumper.cpp` | Reject a negative (unknown) signed-size estimate with a clear error before it reaches CheckFeeRate, avoiding an abort or a misleading fee message. | [FND-197397](https://shrincs.review/findings/FND-197397/) |