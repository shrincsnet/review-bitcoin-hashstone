# Changes and sources — Fix secp521r1 build guard, wide-multiply macro conflict, and padded-struct memcmp in test

secp521r1.h never defines SECP521R1_NO_BUILD, so the build-order check in p521_impl.h cannot fire. util.h can leave both INT128 and INT64 defined while field.h and the curve files pick opposite backends. test_verify.c compares padded silentpayments structs with memcmp.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/include/secp521r1.h` | Define SECP521R1_NO_BUILD when the header is processed without SECP521R1_BUILD so premature inclusion is diagnosed by the implementation header. | [FND-308806](https://shrincs.review/findings/FND-308806/) |
| `src/secp521r1/src/util.h` | Emit a compile error if both wide-multiply backend macros are defined after selection, preventing mismatched field and curve constant layouts. | [FND-308782](https://shrincs.review/findings/FND-308782/) |