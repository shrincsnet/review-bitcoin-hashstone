# Reproduction — Fix P-521 Co-Z fast-path magnitude and add a zero-tweak guard to pubkey tweak_mul

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/eckey.h`
- `src/secp521r1/p521/src/eckey_impl.h`
- `src/secp521r1/p521/src/ecmult_impl.h`

## Cited source locations

- `src/secp521r1/p521/src/ecmult_impl.h:213-226` (`p521_ecmult Co-Z fast path`) — FND-190670
- `src/secp521r1/p521/src/ecmult_impl.h:68-78` (`p521_ecmult_odd_multiples_table fallback`) — FND-190670
- `src/secp521r1/p521/src/group.h:34-38` (`P521_GE_Y_MAGNITUDE_MAX and P521_GEJ_Y_MAGNITUDE_MAX`) — FND-190670
- `src/secp521r1/p521/src/group_impl.h:34-92` (`p521_ge_verify, p521_gej_verify, and p521_ge_set_xy`) — FND-190670
- `src/secp521r1/p521/src/group_impl.h:799-812` (`p521_gej_add_ge magnitude-4 y and Z=1 infinity branch`) — FND-190670
- `src/secp521r1/p521/src/field_impl.h:280-288` (`p521_fe_cmov magnitude tracking`) — FND-190670
- `src/secp521r1/p521/src/field_impl.h:347-354` (`p521_fe_half magnitude update`) — FND-190670
- `src/secp521r1/p521/src/eckey_impl.h:124-137` — FND-189375
- `src/secp521r1/p521/src/eckey.h:33-36` — FND-189375
- `src/secp521r1/p521/src/p521_impl.h:758-782` — FND-189375
- `src/secp521r1/p521/src/scalar_impl.h:209-233` — FND-189375
- `src/secp521r1/p521/src/ecmult_const_impl.h:248-277` — FND-189375
- `src/secp521r1/p521/src/group_impl.h:113-131` — FND-189375
- `src/secp521r1/p521/src/test_verify.c:1221-1224` — FND-189375

## Suggested fix for FND-190670

Weakly normalize a local copy of `a->y` to magnitude 1 before calling `p521_ge_set_xy` in the `z == 1` fast path of `p521_ecmult`.

## Suggested fix for FND-189375

Document the non-zero tweak precondition at the header declaration and give the helper a failure return or a verification-build assertion, matching its sibling, so a violated precondition is reported instead of writing infinity.
