# Changes and sources — Require explicit key_version for 0xc2 in SignatureHashSchnorr

The helper defaults key_version to 0 and writes it for TAPSCRIPT_C2 with no check against key size, so a caller omitting it for a 48-byte SHRINCS key silently gets the 32-byte-key message. Make the argument explicit for 0xc2 and share one checked mapping among the verifier checkers.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.h` | Documents that 0xc2 callers must pass key_version explicitly, since the default of 0 only matches 32-byte keys. | [FND-335140](https://shrincs.review/findings/FND-335140/) |