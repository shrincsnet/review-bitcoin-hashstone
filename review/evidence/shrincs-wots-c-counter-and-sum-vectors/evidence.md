# Recorded evidence — Add WOTS+C grind-counter and sum-240 vectors and derive the constant sum from the width

Question: Should the SHRINCS tests include valid signatures with grind counters above 255 and invalid signatures rejected only by the digit-sum check, and should the constant 240 be derived or static_asserted rather than hard-coded?

## FND-186486 — The SHRINCS verifier's shared test vectors never use a WOTS+C grinding counter above 255

- Severity: **informational** · Reviews: 4
- Full record: [FND-186486](https://shrincs.review/findings/FND-186486/)

The PR 6 C++ H_grind call matches BIP 363 byte for byte and accepts BIP-signed signatures with counters 268-393. But no valid stateful vector has a counter above 207, so a verifier that rejects counters above 255 passes every vector and the byte-flip loop.

### What is happening

This is about the verifier's tests in the Bitcoin Core pull request, not SHRINCS itself. The C++ grinding hash matches the BIP, but every valid stateful test vector has a counter of 207 or less. A verifier that rejects counters above 255 passes all 44 vectors and the byte-flip test, yet rejects real signatures with counters 268 to 393.

### Why it matters

About 2% of stateful signatures need a counter above 255. A one-byte limit added later would make nodes reject those signatures while the tests stay green.

## FND-190068 — No test vector of the C++ SHRINCS verifier is rejected only by the WOTS+C constant-sum check (sum == 240)

- Severity: **informational** · Reviews: 3
- Full record: [FND-190068](https://shrincs.review/findings/FND-190068/)

Grind keeps the first 16 SHA-256 bytes and Nibbles<32> splits them high nibble first, as the reference does. But no shared vector or unit test is rejected by the sum == 240 check alone: without it, or with >= 240 or <= 240, all 44 vectors and every negative case keep their verdicts.

### What is happening

This is about the port's tests, not SHRINCS itself. The vectors would catch a change to the truncation, nibble order or constant. But no vector or unit test is rejected by the sum check alone: each also fails the final comparison with sf_root. With the check deleted, or weakened to "at least 240" or "at most 240", all 44 vectors (src/test/data/shrincs_vectors.json) and every negative unit test case keep their results.

### Why it matters

The sum check stands in for a Winternitz checksum. Without it, or with "at least 240", a published signature could become one for another message without the secret seed whenever the new index list is at least the old one in every position. All three changes would make nodes accept signatures that BIP 363 rejects, unnoticed by the tests. Today's code is correct.

## FND-199376 — The constant sum 240 is a bare literal with no guard, and a libshrincs comment gives a different formula

- Severity: **informational** · Reviews: 3
- Full record: [FND-199376](https://shrincs.review/findings/FND-199376/)

The BIP derives WOTS_C_CONSTANT_SUM by formula, but the hashstone C++ verifier and libshrincs write 240 as a literal with no compile-time tie to the chain width. The libshrincs comment ceildiv(COUNT*MAX, 2) matches the BIP formula only when the width divides 128.

### What is happening

This concerns two C implementations of SHRINCS, not the scheme itself. Neither ties 240 to the chain width through a compile-time check, a derivation or a named test, and both hard-code four-bit digits when splitting the hash. The libshrincs comment is also not the BIP's formula: the two agree at width 4, but differ at widths such as 3, 5, 6 and 7.

### Why it matters

At the deployed width of 4 nothing differs, so no signature is affected. If someone edits the width, the literal and the digit splitting do not follow, and the only symptom is valid test vectors failing at run time with no pointer to the cause. A reader who trusts the comment would also compute the wrong constant for widths that do not divide 128.
