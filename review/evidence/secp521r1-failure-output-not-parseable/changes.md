# Changes and sources — Fill secp521r1 Schnorr and adaptor failure outputs with an unparseable pattern

Zero-filled 132-byte failure outputs parse as a valid R = (0, +sqrt(b)) with s = 0, unlike ec_pubkey_serialize, which already uses 0xFF. Switch all failure paths to 0xFF and add tests that failed outputs do not parse.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h` | Failure paths in schnorrsig_sign, adaptor_presign and adaptor_adapt now write 0xFF bytes instead of zeros, so the output never parses as a valid R point. | [FND-333995](https://shrincs.review/findings/FND-333995/) |