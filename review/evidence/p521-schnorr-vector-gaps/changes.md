# Changes and sources — Add P-521 Schnorr vectors for flipped R parity and wrong key/signature lengths

No current vector signs over a flipped R parity bit, so an x-only verifier that compares only x(sG - eP) with x(R) passes all 23 rows. The differential harness also never changes key or signature lengths and never replays test-vectors.csv. Add the missing invalid row and the length mutations.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Check that P521Verify rejects keys of 0, 1, 64, 65 and 67 bytes and the 133-byte uncompressed and hybrid SEC1 forms of each valid vector's key. | [FND-319665](https://shrincs.review/findings/FND-319665/) |