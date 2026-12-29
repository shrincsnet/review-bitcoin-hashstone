# Recorded evidence — Add a WINDOW_G guard to the generated secp521r1 precomputed ecmult table

Question: Should the generated p521 ecmult table fail at compile time when ECMULT_WINDOW_SIZE is not 13?

## FND-327630 — precompute_ecmult.c emits unguarded [2048] table definitions breaking non-13 ECMULT_WINDOW_SIZE

- Severity: **low** · Reviews: 2
- Full record: [FND-327630](https://shrincs.review/findings/FND-327630/)

In bitcoin-hashstone/bitcoin ef3f209768f6, precompute_ecmult.c emits hardcoded p521_pre_g[2048] arrays without a WINDOW_G #error guard, failing compilation or reading OOB for non-13 ECMULT_WINDOW_SIZE.

### What is happening

`precompute_ecmult.c` (lines 37–40, 76–85) omits `#if WINDOW_G != 13 #error ...` and emits literal `const p521_ge_storage p521_pre_g[2048]` after `#include "precomputed_ecmult.h"` (`precomputed_ecmult.c` lines 1–8). Compiling `precomputed_ecmult.c` with any `-DECMULT_WINDOW_SIZE` in `2..12` or `14..24` fails with conflicting ISO C array types (`[1L << (w - 2)]` vs `[2048]`), and compiling `secp521r1.c` with `ECMULT_WINDOW_SIZE > 13` against default `precomputed_ecmult.o` links cleanly and reads out-of-bounds past `p521_pre_g[2048]`.

### Why it matters

`src/crypto/p521/CMakeLists.txt` passes `ECMULT_WINDOW_SIZE=13` across all three units in `bitcoin_p521`, so Core's default CMake build is unaffected. Standalone or custom builds overriding `ECMULT_WINDOW_SIZE` fail to compile (even for smaller windows `2..12`) without regenerating `precomputed_ecmult.c`, and per-file flag overrides lack link-time bounds checks.
