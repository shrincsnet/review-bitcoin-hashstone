# Changes and sources — Add 0xc2 vectors for untaken OP_IF, x = p secp256k1 key and exact mixed-key weight, and name the OP_VERIFY timing item

Each case is currently untested, so a validator that charges weight in an unexecuted branch, rejects the empty-signature key too early, or miscounts mixed-key weight would pass every stored test. The OP_VERIFY timing row also omits the item (the truth test stops at the first nonzero byte), so the 4.2 s figure cannot be reproduced. Add fixed-expectation vectors and tests and fix the doc row.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/tapscript_c2_tests.cpp` | Adds a test that a 48-byte SHRINCS check in an untaken OP_IF branch (stateless and oversized invalid signatures) is neither charged nor checked, paired with an executed check that leaves the budget below 750. | [FND-325051](https://shrincs.review/findings/FND-325051/) |
| `src/test/tapscript_c2_tests.cpp` | Adds the secp256k1 counterpart of the P-521 x = p case: empty signature succeeds unchecked, a 64-byte control signature fails with a script error. | [FND-317570](https://shrincs.review/findings/FND-317570/) |
| `src/test/tapscript_c2_tests.cpp` | Adds a leaf mixing 32-, 48- and 66-byte keys and checks success at exactly 411 (stateful) or 1001 (stateless) and the validation weight error one below. | [FND-302699](https://shrincs.review/findings/FND-302699/) |