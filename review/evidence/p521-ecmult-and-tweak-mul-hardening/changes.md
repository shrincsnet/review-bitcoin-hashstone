# Changes and sources — Fix P-521 Co-Z fast-path magnitude and add a zero-tweak guard to pubkey tweak_mul

The Z == 1 fast path in p521_ecmult passes a magnitude-4 y into a function that accepts at most magnitude 3, which aborts VERIFY builds on valid inputs such as p521_gej_add_ge(O, G). Separately, p521_eckey_pubkey_tweak_mul is void and has no non-zero tweak check, unlike the privkey helper. The PR fixes the magnitude issue and documents or enforces the precondition.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/src/ecmult_impl.h` | Normalize a local copy of the Jacobian y before p521_ge_set_xy on the Z == 1 fast path so magnitude-4 inputs stay within the affine limit. | [FND-190670](https://shrincs.review/findings/FND-190670/) |
| `src/secp521r1/p521/src/eckey_impl.h` | Return a status from p521_eckey_pubkey_tweak_mul that reports a zero tweak as failure, matching the privkey sibling. | [FND-189375](https://shrincs.review/findings/FND-189375/) |
| `src/secp521r1/p521/src/eckey.h` | Update the declaration to the new int return and document the non-zero tweak precondition. | [FND-189375](https://shrincs.review/findings/FND-189375/) |