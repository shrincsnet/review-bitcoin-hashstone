# Reproduction — Fix P-521 tweak_mul aliasing and add missing VERIFY checks

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/group_impl.h`
- `src/secp521r1/p521/src/p521_impl.h`

## Cited source locations

- `src/secp521r1/p521/src/p521_impl.h:758-782` (`secp521r1_ec_pubkey_tweak_mul`) — FND-307677
- `src/secp521r1/p521/include/secp521r1.h:345-356` (`secp521r1_ec_pubkey_tweak_mul`) — FND-307677
- `p521/src/p521_impl.h:728-750` (`secp521r1_ec_pubkey_tweak_mul`) — FND-307677
- `src/secp521r1/p521/src/group_impl.h:814-875` (`p521_gej_impl_add_ge_incomplete, p521_gej_impl_rescale`) — FND-305785
- `src/secp521r1/p521/src/group_impl.h:33-51` (`p521_ge_verify, p521_gej_verify`) — FND-305785
- `src/secp521r1/p521/src/group_impl.h:113-131` (`p521_ge_impl_set_gej, p521_ge_set_gej`) — FND-305785
- `src/secp521r1/p521/src/field_impl.h:306-314` (`p521_fe_inv zero-preserving check`) — FND-305785
- `src/secp521r1/p521/src/ecmult_const_impl.h:148-152` (`p521_ecmult_const caller`) — FND-305785

## Suggested fix for FND-307677

Remove the redundant `memset(pubkey, 0, sizeof(*pubkey))` at line 770 of `p521_impl.h` (or move it after line 774), since lines 777 to 778 already write or zero `pubkey`.

## Suggested fix for FND-305785

Add `VERIFY_CHECK(!p521_fe_normalizes_to_zero_var(&h));` in `p521_gej_impl_add_ge_incomplete` and `VERIFY_CHECK(a->infinity || !p521_fe_normalizes_to_zero_var(&a->z));` in `p521_gej_verify`.
