# Changes and sources — Remove quadratic and uncapped scans in joinpsbts and DataFromTransaction

AddInput copies PSBTInput by value in its lambda and does a linear std::find_if per input, giving O(N^2) behavior in joinpsbts. DataFromTransaction omits PrecomputedTransactionData and scans uncapped P2WSH multisig stacks. Fix both with narrow changes.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Capture psbtin by reference in the duplicate-input check so each AddInput call no longer deep-copies the whole PSBTInput. | [FND-323294](https://shrincs.review/findings/FND-323294/) |