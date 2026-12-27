# Changes and sources — Tighten P-521 curve generator assertions and make p521_u128_add alias-safe

The generator never asserts WNAF_LEN == SC_BITS + 1 or WNAF_HALF_LEN >= SC_SPLIT_G + 1, and a comment claims a 93.75% headroom bound that check_bounds does not check. The emitted p521_u128_add also loses its carry when the destination aliases the source. The PR adds the assertions, fixes the comment or the check, and makes the helper alias-safe in both the generator and the regenerated header.

| File | Reason | Findings |
| --- | --- | --- |
| `src/secp521r1/p521/tools/gen_curve.py` | Name the scalar/wNAF length constants, assert their required relations, assert the 15*2^124 row bound and 2^63 sum-digit bound the emitted comment claims, and emit an alias-safe p521_u128_add. | [FND-195690](https://shrincs.review/findings/FND-195690/) · [FND-195730](https://shrincs.review/findings/FND-195730/) · [FND-191313](https://shrincs.review/findings/FND-191313/) |
| `src/secp521r1/p521/src/curves/secp521r1_field_mul.h` | Mirror the generator change: p521_u128_add saves the old low half so the carry is right when r aliases a. | [FND-191313](https://shrincs.review/findings/FND-191313/) |