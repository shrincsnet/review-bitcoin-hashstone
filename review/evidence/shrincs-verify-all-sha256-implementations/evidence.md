# Recorded evidence — Run SHRINCS vectors under every available SHA-256 implementation

Question: Should the SHRINCS unit tests be repeated under each compiled SHA-256 transform rather than only the one the host auto-selects?

## FND-198939 — The SHRINCS unit test runs its vectors under only the SHA-256 implementation the host selects

- Severity: **informational** · Reviews: 3
- Full record: [FND-198939](https://shrincs.review/findings/FND-198939/)

At 99618baa, src/test/shrincs_tests.cpp calls shrincs::Verify only under the transform SHA256AutoDetect() picks once in kernel::Context; no test forces the standard, SSE4, SHA-NI or ARMv8 transform or compares the same verdicts across them.

### What is happening

Each test process therefore runs the verifier under one implementation only, the one the machine picks, and never under the others. No test asks the detector for a subset of implementations to force the standard, SSE4, SHA-NI or ARMv8 code, and no test compares verdicts between implementations. This concerns the implementation's test suite, not the specification text.

### Why it matters

A defect in one transform, or in how one implementation reads a copied hash state, would not show on a machine that selects another implementation. x86 machines with SHA-NI select that code, so the SSE4 and standard code never run there; the detector's start-up check tests only the implementation it selected. No current output is known to be wrong.
