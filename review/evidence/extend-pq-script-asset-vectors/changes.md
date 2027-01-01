# Changes and sources — Add missing SHRINCS sighash, vout, annex and unknown-key CHECKSIGADD vectors

The shared script vectors never exercise four behaviors: SHRINCS signatures over SIGHASH_NONE and ANYONECANPAY, vout values above 44, signed annexes with non-zero payload bytes, and OP_CHECKSIGADD with an empty signature on an unknown key type. A verifier could get each of these wrong and still pass every row. The PR adds vectors covering them and regenerates the JSON files.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/pq_script_assets.json` | Adds two failing SHRINCS rows with hash types 0x80 and 0xff, reusing an existing spend and changing only the trailing hash-type byte, so the verifier must reject both. | [FND-369834](https://shrincs.review/findings/FND-369834/) |