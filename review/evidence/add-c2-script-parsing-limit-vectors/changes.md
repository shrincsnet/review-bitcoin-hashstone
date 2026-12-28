# Changes and sources — Add 0xc2 vectors for large scripts, truncated PUSHDATA, opcode 0xff and OP_SUCCESSx ordering

No 0xc2 vector has a leaf over 10,000 bytes, ends inside a PUSHDATA length header, uses opcode 0xff, or pairs an OP_SUCCESSx leaf with an invalid control block. Implementations that skip these rules still pass every row. Add the missing cases to both vector files and the functional test.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Add a valid 0xc2 leaf script over 10,000 bytes so the script-size exemption is pinned alongside the existing opcode-count case. | [FND-196745](https://shrincs.review/findings/FND-196745/) |
| `test/functional/feature_tapscript_c2.py` | Add PUSHDATA1, PUSHDATA2 and PUSHDATA4 leaves that end inside the length header and expect the bad-opcode error. | [FND-196782](https://shrincs.review/findings/FND-196782/) |
| `test/functional/feature_tapscript_c2.py` | Add lone 0xff, `00 63 ff 68 51` and `ff 50` leaves to cover the 0xff boundary of OP_SUCCESSx. | [FND-199873](https://shrincs.review/findings/FND-199873/) |
| `test/functional/feature_tapscript_c2.py` | Let attempt() take a custom control block and spend an OP_SUCCESSx leaf with a flipped Merkle path or wrong internal key, expecting the program mismatch error. | [FND-199555](https://shrincs.review/findings/FND-199555/) |