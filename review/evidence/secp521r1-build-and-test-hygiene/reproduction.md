# Reproduction — Fix secp521r1 build guard, wide-multiply macro conflict, and padded-struct memcmp in test

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/include/secp521r1.h`
- `src/secp521r1/src/util.h`

## Cited source locations

- `src/secp521r1/p521/include/secp521r1.h:1-385` (`Complete public header (SECP521R1_H, SECP521R1_API, SECP521R1_ARG_NONNULL, secp521r1_context_static,`) — FND-308806
- `src/secp521r1/p521/src/p521_impl.h:7-82` (`SECP521R1_NO_BUILD build-order guard, ARG_CHECK, and secp521r1_context_static`) — FND-308806
- `src/secp521r1/src/util.h:315-345` (`SECP256K1_WIDEMUL backend selection cascade`) — FND-308782
- `src/secp521r1/p521/src/field.h:27-35` (`SECP256K1_WIDEMUL_INT128 vs SECP256K1_WIDEMUL_INT64 header selection`) — FND-308782
- `src/secp521r1/p521/src/curves/secp521r1.h:5-50` (`SECP256K1_WIDEMUL_INT64 branch for curve constants`) — FND-308782
- `src/secp521r1/p521/src/precompute_ecmult.c:18-35` (`print_fe32`) — FND-308782
- `src/secp521r1/p521/src/field_9x58.h:1-38` (`Distributed`) — FND-308782
- `src/secp521r1/p521/src/test_verify.c:877-888` (`test_silentpayments`) — FND-314770
- `src/secp521r1/p521/include/secp521r1_silentpayments.h:194-199` (`secp521r1_silentpayments_found_output`) — FND-314770

## Suggested fix for FND-308806

Inside the `SECP521R1_H` guard in `src/secp521r1/p521/include/secp521r1.h`, define `SECP521R1_NO_BUILD` when `SECP521R1_BUILD` is absent, before consumer-mode attribute selection. This lets `src/secp521r1/p521/src/p521_impl.h:36-38` diagnose premature inclusion.

## Suggested fix for FND-308782

Add `#if defined(SECP256K1_WIDEMUL_INT128) && defined(SECP256K1_WIDEMUL_INT64)` followed by `#error` in `src/secp521r1/src/util.h` after the selection cascade completes. Optionally align selector order in the curve-header generator script (regenerating `src/secp521r1/p521/src/curves/secp521r1.h`) and `src/secp521r1/p521/src/precompute_ecmult.c`.

## Suggested fix for FND-314770

Replace `memcmp` at `src/secp521r1/p521/src/test_verify.c` L886-887 with a helper comparing `output.data`, `tweak`, `found_with_label`, and `label.data` when `found_with_label` is non-zero.
