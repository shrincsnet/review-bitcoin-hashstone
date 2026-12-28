# Recorded evidence — Add P-521 library tests for NULL aux signing, tweak aliasing, and SHAKE256 scalar reduction

Question: Should the vendored P-521 library tests directly cover the NULL aux_rand32 signing default, tweak_add with an aliased tweak pointer, and the SHAKE256 66-byte mod-n reduction?

## FND-196760 — No pinned test signs with aux_rand32 NULL, so the zero-aux fallback is never compared with a vector

- Severity: **informational** · Reviews: 4
- Full record: [FND-196760](https://shrincs.review/findings/FND-196760/)

Answer to TASK-955707: no pinned test calls secp521r1_schnorrsig_sign with aux_rand32 NULL or compares that output with p521.py's default or vector row 1. The only pinned caller (test_verify.c L564) passes aux {31:4}; p521_tests.cpp only verifies. Coverage gap only.

### What is happening

No pinned test calls the C signer with `aux_rand32 == NULL` and compares the
output with the Python default or with the zero-aux vector row 1. The only
pinned signer caller, `test_verify.c` L564, passes a 32-byte aux with byte
31 = 4 and compares a stored reference signature. `p521_tests.cpp`, the only
P-521 test the node build compiles, verifies vectors and mutations only and has
no signing call. Row 1 of `p521_schnorr_vectors.json` is reached only through
verification, and no pinned Python test calls `p521.sign` at 99618baa.

### Why it matters

The code matches its documented fallback when read statically, so no divergence
is claimed. But a regression in the NULL substitution would pass every pinned
test, because neither the NULL branch nor the Python default argument is
reachable from them.

## FND-197920 — No library test aliases the tweak into the public key to pin tweak_add ordering

- Severity: **informational** · Reviews: 3
- Full record: [FND-197920](https://shrincs.review/findings/FND-197920/)

Vendored P-521 tweak_add applies tweak66 before clearing the key so overlap does not zero the tweak. Tests pass separate zero, n and -sk arrays; none uses tweak66=pubkey->data, compares a disjoint call, or checks failure clearing. Reverting read-before-clear passes the suite.

### What is happening

This finding is a test-coverage gap in the vendored library tests. The boundary block checks zero, out-of-range and cancelling tweaks, but passes separate arrays for tweak and key; the other call sites likewise use disjoint variables. No test passes a pointer into the public-key object as the tweak, compares that call with the same tweak in separate storage, or checks that a failed call leaves the public-key bytes zeroed.

### Why it matters

Yes as a regression gap. If the clearing statement were moved back before the tweak read, every existing test would still pass, while an overlapping valid tweak would be read as zero and the call would report success with the untweaked key. No current consensus or runtime defect is claimed; the current ordering is correct.

## FND-189962 — p521_tests.cpp has no direct check of the SHAKE256 66-byte mod-n reduction

- Severity: **informational** · Reviews: 4
- Full record: [FND-189962](https://shrincs.review/findings/FND-189962/)

p521_tests.cpp only replays BIP test vectors through the parser and verifier; it never calls the library's SHAKE256 66-byte mod-n scalar reduction, so that step is not differentially checked against the Python reference's hash_to_scalar.

### What is happening

No test in src/test/p521_tests.cpp calls a SHAKE256 expansion
or a scalar reduction. The file never mentions SHAKE256, a
scalar reduction, or the Python reference's hash_to_scalar.
The reduction step is therefore only exercised indirectly,
inside end-to-end signature verification of the BIP vectors.
If the expansion's framing or the reduction were wrong in a
way that still produced verifiable vectors, no test here
would isolate it.

### Why it matters

This is a coverage gap, not a demonstrated defect. The BIP
vectors exercise the reduction end to end, so a gross error
would likely be caught. What is missing is a direct
differential check of the 66-byte expansion and its mod-n
reduction against the Python reference, which is the only
check that localizes a framing or reduction error to the
expansion itself.
