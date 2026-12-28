# Changes and sources — Add 0xc2 vectors for non-zero OP_CODESEPARATOR positions and non-default sighash with annex

Every OP_CODESEPARATOR vector places the opcode at index 0, and every annex vector uses SIGHASH_DEFAULT. This PR adds the cases that distinguish byte offset from opcode index, and the non-default hash types with an annex.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add two codesep leaves (after a data push, after an unexecuted OP_IF branch) with positive and negative signatures that tell opcode index apart from byte offset and executed-opcode count. | [FND-186819](https://shrincs.review/findings/FND-186819/) |
| `test/functional/feature_tapscript_c2.py` | Let sighash, sig and attempt carry an annex, and add 0xc2 annex spends for ALL, NONE, SINGLE and ANYONECANPAY variants including 0x83, an unsigned-annex negative, and an unmatched SIGHASH_SINGLE case. | [FND-189811](https://shrincs.review/findings/FND-189811/) |