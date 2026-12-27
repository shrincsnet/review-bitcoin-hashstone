# Reproduction — Tighten P-521 curve generator assertions and make p521_u128_add alias-safe

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/curves/secp521r1_field_mul.h`
- `src/secp521r1/p521/tools/gen_curve.py`

## Cited source locations

- `src/secp521r1/p521/src/curves/secp521r1_field_mul.h:201-205` (`4+5 Karatsuba invariant comment claiming check_bounds() re-verification`) — FND-195690
- `src/secp521r1/p521/src/curves/secp521r1.h:59-69` (`P521_SC_BITS, P521_SC_SPLIT_G, P521_WNAF_LEN, P521_WNAF_HALF_LEN literals and split comment`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:131-152` (`P521_DEFINE_ECMULT_WNAF length guard and high-scalar condition`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:183-201` (`wNAF buffers, half-buffer pointers and STATIC_ASSERT(2 * HALF_LEN >= LEN)`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:235-251` (`full-width and split-half generator wNAF calls`) — FND-195730
- `src/secp521r1/p521/src/scalar_impl.h:589-612` (`p521_scalar_split_g hardcodes the 261-bit split`) — FND-195730
- `p521/tools/gen_curve.py:197-207` (`standalone copy of the same four literal constants`) — FND-195730
- `src/secp521r1/p521/src/curves/secp521r1_field_mul.h:303-317` (`p521_u128_add, p521_u128_add2, p521_u128_sub`) — FND-191313
- `src/secp521r1/p521/src/curves/secp521r1_field_mul.h:411-427` (`Karatsuba fold call sites with distinct destination and source`) — FND-191313
- `src/secp521r1/src/util.h:315-344` (`SECP256K1_INT128_STRUCT arm selection`) — FND-191313

## Suggested fix for FND-195690

Add an assertion that each folded row is at most 15 * 2^124, and that each sum digit is below 2^63, or reword the comment to state only the bounds the check actually asserts.

## Suggested fix for FND-195730

Add two assertions to `check_bounds()` before the headers are written: one requiring `P521_WNAF_LEN == P521_SC_BITS + 1`, and one requiring `P521_WNAF_HALF_LEN >= P521_SC_SPLIT_G + 1`.

## Suggested fix for FND-191313

Save the old low half in a local before the store, for example `uint64_t lo = r->lo; r->lo = lo + a->lo; r->hi += a->hi + (r->lo < lo);`, or state a non-aliasing precondition on the helper and in `gen_curve.py` lines 370–373, which emits the same three lines.
