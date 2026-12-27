# Recorded evidence — Fix P-521 Co-Z fast-path magnitude and add a zero-tweak guard to pubkey tweak_mul

Question: Should p521_ecmult normalize the Jacobian y before p521_ge_set_xy on the Z == 1 path, and should p521_eckey_pubkey_tweak_mul reject a zero tweak like its sibling?

## FND-190670 — p521_ecmult Co-Z fast path aborts VERIFY builds on valid magnitude-4 Jacobian y when Z equals 1

- Severity: **low** · Reviews: 3
- Full record: [FND-190670](https://shrincs.review/findings/FND-190670/)

In PR 6 (99618baa), p521_ecmult's new Z == 1 Co-Z fast path (ecmult_impl.h:218-220) passes Jacobian a->y (max magnitude 4) directly to p521_ge_set_xy (max magnitude 3), regressing against the fallback path and aborting VERIFY builds on valid p521_gej outputs like p521_gej_add_ge(O, G).

### What is happening

Valid Jacobian operations produce `y` at magnitude 4 even when `z` equals 1. Constant-time mixed addition (`p521_gej_add_ge`) computes `y` at magnitude 4 and, when adding the point at infinity to any affine point, copies that point with `z` set to 1 while retaining magnitude 4 on `y`. Passing that verified Jacobian point to `p521_ecmult` with any non-zero scalar enters the fast path and aborts verification builds because 4 exceeds 3, regressing against the fallback table builder, which accepts magnitude 4 cleanly.

### Why it matters

Release builds weakly normalize `y` inside the Co-Z helpers, and current callers pass points with `y` magnitude at most 3, so live verification arithmetic is unaffected today. It remains a low-severity internal contract bug: any future caller or test chaining Jacobian addition into `p521_ecmult` aborts verification builds.

## FND-189375 — p521_eckey_pubkey_tweak_mul omits the non-zero tweak check its sibling makes

- Severity: **low** · Reviews: 4
- Full record: [FND-189375](https://shrincs.review/findings/FND-189375/)

In PR 6, p521_eckey_pubkey_tweak_mul (eckey_impl.h:130-137) is void and omits the zero-tweak check its sibling privkey helper and the upstream version make; its sole caller enforces non-zero today, so severity is low. GRV-073005/GRV-076357 covered the upstream baseline, not this rewrite.

### What is happening

This is about one implementation, not the SHRINCS text. The comment delegates a non-zero tweak requirement to callers, but this void helper performs no check, unlike its sibling p521_eckey_privkey_tweak_mul at lines 124-128 and unlike the upstream version of itself. Every current caller enforces non-zero today, yet a direct call with a zero tweak silently writes the point at infinity and zero affine coordinates into the key rather than reporting failure.

### Why it matters

A future or alternate internal caller that passes a zero tweak would silently corrupt the point to infinity with no error path. Existing public paths are unaffected because the public wrapper substitutes one for zero or overflowing tweaks before the helper and zeroes the output on failure.
