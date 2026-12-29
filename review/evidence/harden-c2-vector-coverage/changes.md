# Changes and sources — Harden 0xc2 test vectors: stack order, SIGHASH_SINGLE key mix, and entry 35 description

Add twin vectors where the first stack element is 600 zero bytes, so a skipped move turns a true result into a false one. Add a P2MR 0xc2 leaf mixing 32-, 48- and 66-byte keys under SIGHASH_SINGLE, each signature using its own key_version. Correct the entry 35 description in both vector files to say it is charged 160 and rejected for invalid signature size.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/large_stack_item_tests.cpp` | Added a test where the bottom stack element is 600 zero bytes, so each stack move must run for the spend to succeed, and a skipped move fails with an eval-false error. | [FND-317057](https://shrincs.review/findings/FND-317057/) |