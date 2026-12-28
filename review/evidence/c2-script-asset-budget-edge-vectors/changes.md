# Changes and sources — Add 0xc2 script vectors for unknown-key CHECKSIG in dead branches and empty signatures at zero budget

Add asset rows with an unknown-key OP_CHECKSIG inside a non-executed OP_IF branch, with exact-budget variants, and rows spending the validation budget down to exactly 0 before an empty signature check for SHRINCS, 32-byte, and unknown-length keys.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds five 0xc2 leaves and spends for an unknown-key OP_CHECKSIG in a false OP_IF branch (standard relay plus exact-budget and one-short variants) and for an empty signature at a budget of exactly 0 for 48-byte SHRINCS, 49-byte unknown and 32-byte keys. Also raises the funded output count so the extra spends have outputs. | [FND-285423](https://shrincs.review/findings/FND-285423/) · [FND-290119](https://shrincs.review/findings/FND-290119/) |