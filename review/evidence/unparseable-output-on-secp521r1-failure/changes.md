# Changes and sources — Write unparseable bytes to secp521r1 outputs on failure

On failure these four functions return 0 but leave zeroed output that their own parsers accept. The change makes them write bytes that fail to parse, matching the existing rule for packed66 pubkey serialization, and adds tests confirming that each failure output is rejected by its parser.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/p521_impl.h` | On failure secp521r1_ecdsa_sign now writes 0xFF bytes into the signature instead of leaving a zeroed r = s = 0 value. | [FND-391603](https://shrincs.review/findings/FND-391603/) |