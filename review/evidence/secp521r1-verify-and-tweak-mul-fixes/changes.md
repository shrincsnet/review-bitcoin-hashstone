# Changes and sources — Fix P-521 tweak_mul aliasing and add missing VERIFY checks

tweak_mul memsets pubkey before reading tweak66, so an overlapping out-of-range tweak is silently truncated to a valid scalar and returns 2*P. The incomplete addition omits VERIFY_CHECK(h != 0) and p521_gej_verify omits Z != 0, so -DVERIFY builds accept degenerate outputs. Both are fixes in the vendored P-521 library.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/p521_impl.h` | Stop clearing pubkey before tweak66 is read in secp521r1_ec_pubkey_tweak_mul, so overlapping tweak input is not corrupted. | [FND-307677](https://shrincs.review/findings/FND-307677/) |
| `src/secp521r1/p521/src/group_impl.h` | Assert h != 0 in the incomplete mixed addition and Z != 0 for non-infinity points in the Jacobian verifier, so degenerate inputs are caught in VERIFY builds. | [FND-305785](https://shrincs.review/findings/FND-305785/) |