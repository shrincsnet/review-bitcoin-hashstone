# Changes and sources — Print flags value in random-flag transaction test failure message

The failure message in the random-combination path prints the loop entry name, but the flags are drawn independently, so a failing combination (such as one with the TAPSCRIPT_C2 bit set) cannot be reconstructed. Printing the integer flags value, as tx_valid already does, fixes this.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/transaction_tests.cpp` | Print the integer flags value passed to CheckTxScripts in the random-flags failure message instead of the unrelated loop entry name, so failures can be reconstructed. | [FND-338479](https://shrincs.review/findings/FND-338479/) |