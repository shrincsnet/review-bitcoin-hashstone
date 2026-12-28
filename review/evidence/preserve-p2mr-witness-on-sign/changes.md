# Changes and sources — Preserve existing P2MR witnesses when signing transactions

ProduceSignature leaves WITNESS_V2_P2MR out of the witness-preserving branch. As a result, SignTransaction and bitcoin-tx sign wipe valid pre-signed P2MR witnesses, and bitcoin-tx prints the result with no error. The PR fixes the branch and adds tests that pre-signed witnesses stay byte-identical.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sign.cpp` | Non-P2SH P2MR inputs now set the witness flag like Taproot, so an existing witness the signer cannot regenerate is kept instead of being cleared. | [FND-186001](https://shrincs.review/findings/FND-186001/) · [FND-197551](https://shrincs.review/findings/FND-197551/) |