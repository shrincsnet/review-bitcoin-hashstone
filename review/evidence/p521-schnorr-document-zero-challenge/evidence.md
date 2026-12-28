# Recorded evidence — Document that a zero challenge (e = 0) is not special in the P-521 Schnorr draft

Question: Should the draft state that e = 0 is accepted exactly when s*G = R, that it is negligibly likely, and that no vector can exercise it?

## FND-189703 — The draft rejects a zero nonce and says why no vector has one, but never mentions a zero challenge

- Severity: **informational** · Reviews: 4
- Full record: [FND-189703](https://shrincs.review/findings/FND-189703/)

bip-p521-schnorr.md fails on k = 0 (L81) and notes no vector can hold one (L158), but never mentions e = 0, accepted iff s*G = R (L104-105). No vector can reach it (129 of 2^528 hashes): a verifier rejecting e = 0 still passes every vector. Generic forging via e = 0 costs ~2^521 hashes.

### What is happening

This concerns a P-521 Schnorr draft, not SHRINCS. The draft never mentions e = 0. Line 105 then accepts exactly when s*G = R, and P drops out of that equation; the reference code and the vendored libsecp521r1 copy agree. e = 0 needs a hash output divisible by n (129 of 2^528), so no vector with it can be built, and unlike for k the draft does not say so.

### Why it matters

Not for unforgeability: with s chosen first, R = s*G and r are fixed, and acceptance needs the SHAKE256 output to hit those 129 values, about 2^521 hash calls; a collision search does not help, the target being fixed. But a verifier that rejects e = 0, as line 81 does for k, or mishandles it in a rewritten multiplication passes every vector, and the draft's random test almost surely.
