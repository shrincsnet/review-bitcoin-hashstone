# Changes and sources — Add output-side tests for P2MR in IsStandardTx and RPC decoding

Add direct IsStandardTx cases and RPC functional cases for version 2 outputs: standard and malformed outputs, createrawtransaction and sendtoaddress, decodepsbt output and leaf version, and spent-prevout decoding.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/script_standard_tests.cpp` | Adds direct IsStandardTx cases for OP_2 outputs with 32-byte, 33-byte and malformed programs, and a mainnet bc1z encode/decode round-trip for a 32-byte v2 program. | [FND-193038](https://shrincs.review/findings/FND-193038/) |
| `test/functional/feature_p2mr.py` | Asserts createrawtransaction on a fixed v2 address yields OP_2 plus the 32-byte program, and that a block spending a P2MR output shows the right prevout type and address in getblock verbosity 3. | [FND-192602](https://shrincs.review/findings/FND-192602/) · [FND-197584](https://shrincs.review/findings/FND-197584/) |