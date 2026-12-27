# Recorded evidence — Tighten P-521 curve generator assertions and make p521_u128_add alias-safe

Question: Should gen_curve.py assert every bound and length relation that the emitted C headers and comments rely on, and should p521_u128_add tolerate r == a?

## FND-195690 — gen_curve comment says 93.75% row headroom is re-verified; check_bounds asserts only < 2^128

- Severity: **informational** · Reviews: 3
- Full record: [FND-195690](https://shrincs.review/findings/FND-195690/)

The emitted comment at secp521r1_field_mul.h L205 says folded accumulator rows stay <= 93.75% of 2^128 and are re-verified in check_bounds(), but gen_curve.py check_bounds asserts only col < 2^128 and xs64 < 2^64; a schedule peaking at 98% would pass while the comment becomes false.

### What is happening

This concerns the P-521 field-arithmetic generator, not SHRINCS itself. The bounds check asserts that each folded row is below 2^128 and that the Karatsuba sum digits are below 2^64. It never compares a row with 93.75% of 2^128 or a sum digit with 2^63, so the two tighter figures in the comment are not enforced.

### Why it matters

Today the rows really do peak at 93.75% of 2^128, so nothing is wrong yet. But a later change to the emitted schedule could put a row at, say, 98% of 2^128: every assertion would still pass, while the header would keep claiming the 93.75% ceiling and its re-verification. The hard overflow bound would still be checked; only the documented headroom would be unenforced.

## FND-195730 — Curve generator emits the wNAF length constants without asserting their required relations

- Severity: **informational** · Reviews: 3
- Full record: [FND-195730](https://shrincs.review/findings/FND-195730/)

check_bounds() in p521/tools/gen_curve.py never asserts WNAF_LEN == SC_BITS + 1 or WNAF_HALF_LEN >= SC_SPLIT_G + 1; the four constants are literals and the only C check is STATIC_ASSERT(2 * WNAF_HALF_LEN >= WNAF_LEN).

### What is happening

This concerns the vendored P-521 library rather than SHRINCS itself. The four constants are literals copied into the header without a generator check. A future edit that changed one literal alone would still emit a header and pass every generator assertion and the single compile-time assertion; the recoder would then receive a buffer shorter than the scalar width it must cover.

### Why it matters

The values are consistent today (522 is 521 plus 1, and 265 is at least 261 plus 1). A drift would not be caught before a regenerated header reaches the recoder, so scalar multiplication could silently return a wrong result with no test failing.

## FND-191313 — p521_u128_add loses the carry when the destination aliases the source

- Severity: **low** · Reviews: 3
- Full record: [FND-191313](https://shrincs.review/findings/FND-191313/)

field_mul.h L303-306: p521_u128_add stores r->lo then tests r->lo < a->lo; with r == a the test compares the new value with itself, is always false, and the carry is lost (a->lo = 1<<63, a->hi = 5 gives 0x0a not 0x0b). add2 and sub read before writing and are exact; no current call aliases.

### What is happening

This is about the P-521 field code, not SHRINCS itself. When `r` and `a` point to the same object, the carry test compares the updated `r->lo` with itself (both names refer to the same storage) and is always false. The high half therefore receives no carry: with `a->lo = 1<<63` and `a->hi = 5`, `p521_u128_add(&a, &a)` returns high half 0x0a instead of 0x0b. `p521_u128_add2` and `p521_u128_sub` read their operands before writing and are exact for the same aliasing.

### Why it matters

It is a latent defect in an internal helper: every generated call site at lines 411–427 passes a separate accumulator `c` and an array element, so no current multiplication result is wrong. A future call or refactor that passes the same object as both arguments would silently lose the carry.
