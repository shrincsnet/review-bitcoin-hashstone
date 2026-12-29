# Recorded evidence — Fix secp521r1 build guard, wide-multiply macro conflict, and padded-struct memcmp in test

Question: Should the vendored secp521r1 define the build-order sentinel, fail on conflicting wide-multiply macros, and avoid raw memcmp on a struct with padding?

## FND-308806 — Hashstone secp521r1 public header omits SECP521R1_NO_BUILD sentinel for build-order guard

- Severity: **low** · Reviews: 2
- Full record: [FND-308806](https://shrincs.review/findings/FND-308806/)

src/secp521r1/p521/src/p521_impl.h:36-38 checks SECP521R1_NO_BUILD to diagnose unintended build order, but src/secp521r1/p521/include/secp521r1.h:1-385 never sets that sentinel in consumer mode, so premature inclusion can retain consumer-mode annotations.

### What is happening

`SECP521R1_NO_BUILD` does not appear in `src/secp521r1/p521/include/secp521r1.h:1-385`. If that header is processed before `SECP521R1_BUILD`, its include guard prevents reevaluation when `p521_impl.h:13` includes it. The sentinel check therefore does not fire unless defined elsewhere, and consumer-mode attributes may remain during implementation compilation.

### Why it matters

Low severity. Normal implementation processing defines `SECP521R1_BUILD` before the first header inclusion. Static evidence does not demonstrate observed check removal, lost exports, or a production verification regression.

## FND-308782 — Hashstone secp521r1 inverts WIDEMUL_INT64 and WIDEMUL_INT128 macro precedence

- Severity: **low** · Reviews: 2
- Full record: [FND-308782](https://shrincs.review/findings/FND-308782/)

In bitcoin-hashstone/bitcoin vendored secp521r1, src/secp521r1/src/util.h:315-344 selects a wide-multiplication backend without checking for an existing opposite derived macro, while src/secp521r1/p521/src/field.h prioritizes INT128 and curve/generator files prioritize INT64.

### What is happening

The cited cascade in `src/secp521r1/src/util.h:315-344` and selector in `src/secp521r1/p521/src/field.h:28-34` do not reject simultaneous definitions of `SECP256K1_WIDEMUL_INT128` and `SECP256K1_WIDEMUL_INT64`. When `SECP256K1_WIDEMUL_INT64` is predefined and the cascade independently selects `SECP256K1_WIDEMUL_INT128` (for example on a target with `SIZE_MAX > 0xffffffff` and no force-selection macro), both macros remain active. `src/secp521r1/p521/src/field.h:28-29` then selects `src/secp521r1/p521/src/field_9x58.h`, while `src/secp521r1/p521/src/curves/secp521r1.h:9-32` defines 21x25 constants (`P521_FE_N` 21, `P521_FE_WORDS` 17) without `P521_MODINV64_LIMBS`, and `src/secp521r1/p521/src/precompute_ecmult.c:21-22` selects the direct 17-element storage-copy branch in `print_fe32` instead of splitting packed 64-bit storage words.

### Why it matters

Low severity as defence-in-depth configuration hardening. With neither derived backend macro predefined, the shown cascade defines exactly one backend and the cited selectors agree; no effect on normal consensus verification is demonstrated. Under conflicting derived definitions, however, the inspected selectors disagree instead of failing centrally.

## FND-314770 — Silent Payments verification test compares padded secp521r1_silentpayments_found_output structs via raw memcmp

- Severity: **low** · Reviews: 2
- Full record: [FND-314770](https://shrincs.review/findings/FND-314770/)

In src/secp521r1/p521/src/test_verify.c (L880-L887), the static-context check compares secp521r1_silentpayments_found_output structs via raw memcmp, spanning 2 interior padding bytes (offsets 198-199) between tweak[66] and int found_with_label.

### What is happening

`output` (132 B) plus `tweak[66]` (66 B) ends at offset 198, so 4-byte alignment of `int found_with_label` at offset 200 creates 2 interior padding bytes at offsets 198-199 (`sizeof == 340` vs 338 B of fields). Under ISO C11 §6.2.6.1p6, member stores leave padding bytes with unspecified values. While `memcmp` itself is defined bytewise comparison (§7.24.4.1), comparing full object representations tests unspecified padding bytes instead of logical member equality.

### Why it matters

Severity is low: the defect is confined to `src/secp521r1/p521/src/test_verify.c` and does not affect production Silent Payments or P-521 signing. Relying on raw `memcmp` over padded structs triggers `clang-tidy` `bugprone-suspicious-memory-comparison` and risks spurious test failures under compilers or sanitizers that poison or clobber padding bytes.
