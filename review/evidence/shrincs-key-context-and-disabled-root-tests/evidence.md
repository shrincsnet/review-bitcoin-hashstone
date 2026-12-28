# Recorded evidence — Add SHRINCS tests for zero-root keys, 49-byte keys and over-long contexts

Question: Should shrincs::Verify tests pin the behavior for disabled-component (zero root) keys, exact public-key length, and the 255-byte context limit independently of other checks?

## FND-198102 — No vector covers a SHRINCS key with a zero root disabling one component

- Severity: **informational** · Reviews: 3
- Full record: [FND-198102](https://shrincs.review/findings/FND-198102/)

BIP 363 allows disabling a signing component with a zero root, but no pinned 0xc2 vector, shared asset, SHRINCS vector or test uses a 48-byte key with a zero pk_seed, sl_root or sf_root, so a verifier that rejects zero roots passes everything.

### What is happening

No test case uses such a key. Every 48-byte key in the 0xc2 test
vectors, the shared script assets and the SHRINCS vectors has
three non-zero components, and no unit or functional test builds
a key with a zero pk_seed, sl_root or sf_root. So the cases do
not distinguish a conforming verifier from one that rejects zero
components outright before computing the signature message.

### Why it matters

A verifier with that extra rejection passes every case, yet
refuses valid spends: a stateless signature under a key whose
sf_root is zeros(16), or a stateful signature under a key whose
sl_root is zeros(16). Both key shapes are explicitly permitted,
so two implementations would disagree on whether such a spend
is valid, with nothing in the cases to catch it.

## FND-193349 — SHRINCS tests omit 49-byte key case; all 31 valid vectors reject chunk swaps

- Severity: **informational** · Reviews: 3
- Full record: [FND-193349](https://shrincs.review/findings/FND-193349/)

At PR 6, shrincs_tests.cpp tests only a 47-byte key and all 44 shrincs_vectors.json rows carry 48-byte keys, so no test calls shrincs::Verify with 49 bytes. No test swaps key chunks, but a clean-room model shows all 31 valid vectors fail every non-identity chunk permutation.

### What is happening

No test in shrincs_tests.cpp and no row of src/test/data/shrincs_vectors.json passes a 49-byte key to shrincs::Verify. The test checks only a 47-byte truncated key at line 73, the malformed-input case uses a 48-byte key at line 114, and all 44 vector rows carry 48-byte keys. No test explicitly swaps the three key chunks either, although a verifier that swaps them would fail all 31 valid vector rows.

### Why it matters

A regression that relaxed the exact length guard at line 345 from not-equal to less-than would accept a valid signature under a 49-byte key with a trailing byte while passing every test and vector. The verifier itself is correct; the gap is in test coverage.

## FND-192496 — The only over-long-context test of shrincs::Verify cannot fail: its 256-byte case is refused on signature size

- Severity: **informational** · Reviews: 3
- Full record: [FND-192496](https://shrincs.review/findings/FND-192496/)

BIP 363 rejects contexts over 255 bytes. In hashstone's shrincs_tests.cpp the one 256-byte case uses a 548-byte zero signature, refused on size, so a Verify without the length check passes every test and vector, yet would accept one signature for a 256-byte and a shorter context.

### What is happening

This concerns the bitcoin-hashstone C++ verifier, not SHRINCS itself. Its check (shrincs.cpp, line 346) is present, but no test depends on it. The only 256-byte context test (shrincs_tests.cpp, lines 124-125) uses 548 zero bytes as the signature; indicator 0 needs 4615 bytes, so the size check at line 361 refuses it anyway. No shared vector has a context over 255 bytes. Without line 346, a 256-byte context is hashed with length byte 0, and one signature verifies for two different contexts.

### Why it matters

Not at this commit: the check is correct and the node always passes a fixed 17-byte context. But a port or refactor that drops the check would pass every test while breaking the context separation BIP 363 promises.
