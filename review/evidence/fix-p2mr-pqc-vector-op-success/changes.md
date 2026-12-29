# Changes and sources — Replace the OP_SUCCESS placeholder in the P2MR PQC construction vectors

Every leaf with a priv_key ends in 0x7f, so each output can be spent with an empty stack and a node mined all 11 such spends. The vectors should use a real check such as OP_CHECKSIG in a 0xc2 leaf with a SHRINCS or P-521 key. If the placeholder is kept on purpose, the file and the BIP must say so.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/script.cpp` | Added a comment explaining that 0x7f is an OP_SUCCESS opcode, so leaves ending in it are anyone-can-spend. This is the only part of the finding that could be addressed without the vector file's contents. | [FND-309230](https://shrincs.review/findings/FND-309230/) |