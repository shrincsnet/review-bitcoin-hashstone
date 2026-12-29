# Recorded evidence — Fix P-521 tweak_mul aliasing and add missing VERIFY checks

Question: Should secp521r1_ec_pubkey_tweak_mul stop zeroing pubkey before reading tweak66, and should the incomplete add and gej verify routines assert h != 0 and Z != 0 in VERIFY builds?

## FND-307677 — secp521r1_ec_pubkey_tweak_mul zeroes pubkey before reading tweak66, corrupting overlapping tweaks

- Severity: **low** · Reviews: 2
- Full record: [FND-307677](https://shrincs.review/findings/FND-307677/)

In bitcoin-hashstone/bitcoin vendored p521_impl.h (L758-782), secp521r1_ec_pubkey_tweak_mul calls memset(pubkey, 0, sizeof(*pubkey)) at L770 before reading tweak66 at L774. If tweak66 overlaps pubkey, an out-of-range tweak >= n is silently zero-truncated into valid scalar 2 and returns 1 with 2*P.

### What is happening

Zeroing `*pubkey` before reading `tweak66` corrupts overlapping inputs, regressing from the earlier library revision and missing the sibling fix in `secp521r1_ec_pubkey_tweak_add` (lines 729 to 733). On a 65-byte shifted overlap, an invalid out-of-range tweak (`0x3d... >= n`) has its high bytes wiped to zero, decodes as scalar `2`, and returns `1` with `2 * P` instead of `0`. On a full overlap, valid scalar `2` is zeroed and rejected with `0`.

### Why it matters

Yes, at low severity. While script verification does not call `tweak_mul`, the vendored library exports this public C API and silently turns an invalid scalar into a successful multiplication.

## FND-305785 — p521_gej_impl_add_ge_incomplete omits VERIFY_CHECK on h != 0 so -DVERIFY passes Z=0 and (0,0)

- Severity: **low** · Reviews: 4
- Full record: [FND-305785](https://shrincs.review/findings/FND-305785/)

In bitcoin-hashstone/bitcoin group_impl.h (L42-50, L113-131, L814-860), p521_gej_impl_add_ge_incomplete omits VERIFY_CHECK(h != 0) and p521_gej_verify omits Z != 0, so G+G or G+(-G) under -DVERIFY passes P521_GEJ_VERIFY with Z=0 and emits off-curve (0, 0) passing P521_GE_VERIFY.

### What is happening

This issue is in the `bitcoin-hashstone/bitcoin` P-521 group implementation (`group_impl.h`), not in the SHRINCS scheme itself. `p521_gej_impl_add_ge_incomplete` omits `VERIFY_CHECK(!p521_fe_normalizes_to_zero_var(&h))` after line 826, and `p521_gej_verify` (lines 42–50) never checks `a->z != 0` when `a->infinity == 0`. Calling it on `G + G` or `G + (-G)` under `-DVERIFY` yields `r->z == 0` with `r->infinity == 0` and silently passes `P521_GEJ_VERIFY(r)`. Converting via `p521_ge_set_gej` (lines 113–131) inverts `0` to `0` (`field_impl.h`, line 312) and outputs off-curve `(0, 0, infinity = 0)`, passing `P521_GE_VERIFY(r)`.

### Why it matters

Impact is low because current `ecmult_const_impl.h` callers (lines 148–152, 211–215) uphold `a != +-b` today. Still, omitting both checks defeats `-DVERIFY` invariant enforcement during testing, fuzzing, and future refactors.
