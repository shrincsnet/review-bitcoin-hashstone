# Changes and sources — Document the cross-scheme threshold and OP_EQUAL cost caveats in the tapscript c2 BIP

The 2-of-3 example across secp256k1, P-521 and SHRINCS is satisfied by the two curve signatures alone, with an empty SHRINCS slot, and the Security section never says so. The OP_EQUAL work bound also only mentions equal elements, although elements differing in the last byte cost about the same. The PR fixes both in the text.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | The SharedStackItem comment now states that OP_EQUAL's unshared-item comparison cost also applies to unequal items of the same length. | [FND-308915](https://shrincs.review/findings/FND-308915/) |