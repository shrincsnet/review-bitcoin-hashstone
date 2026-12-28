# Changes and sources — Add 0xc2 OP_CHECKSIGADD vectors for wrong signatures and 6,000-byte inline keys

No vector shows that a wrong non-empty signature in an unneeded OP_CHECKSIGADD slot fails the script, and none uses 6,000-byte inline keys or signatures. This PR adds both sets.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds 2-of-3 OP_CHECKSIGADD leaves with a wrong non-empty signature in the unneeded slot for 48-byte SHRINCS and 32-byte BIP340 keys, plus empty-signature controls. | [FND-189518](https://shrincs.review/findings/FND-189518/) |
| `test/functional/feature_tapscript_c2.py` | Adds OP_CHECKSIGADD leaves with a 6,000-byte inline unknown key, spent with an empty signature (counter 0) and a 6,000-byte signature (counter 1), with the relay rejection asserted for the large signature. | [FND-190634](https://shrincs.review/findings/FND-190634/) |