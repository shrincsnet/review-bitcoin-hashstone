# Changes and sources — Reject out-of-range sighash_type in Schnorr signing

A value such as 0x100 is narrowed to 0x00 when hashing, but CreateSchnorrSig sees it as nonzero and appends a 0x00 byte, producing a 65-byte signature that verification rejects. Validate the range, or store the field as uint8_t, so hashing and signature serialization agree.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sign.cpp` | Return failure from Schnorr sighash computation when sighash_type does not fit in one byte, so signing never yields a signature the verifier rejects. | [FND-368688](https://shrincs.review/findings/FND-368688/) |
| `src/test/script_tests.cpp` | Add a test that out-of-range sighash types (0x100, 0x181, -1) fail to sign while 0x00, 0x01 and 0x81 sign and verify. | [FND-368688](https://shrincs.review/findings/FND-368688/) |