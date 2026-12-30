# Recorded evidence — Flip every key bit and test long messages in SHRINCS vector test

Question: Should the SHRINCS vector test mutate every bit of each key byte and include messages longer than 201 bytes?

## FND-330654 — The SHRINCS vector test flips only key bit 7 and appends one message byte; seven key bits stay untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-330654](https://shrincs.review/findings/FND-330654/)

The SHRINCS vector test flips only bit 7 of the key and appends one 0x00 byte to the message. Seven key-bit pairs are never set, so 7 single-bit key-drop mutants pass the whole suite; PR 7's cache test covers 5, leaving 2. Messages above 201 bytes are never verified.

### What is happening

The premise holds in both revisions of the test, and the answer to the question is no: no test flips a key bit below 0x80 or flips bits inside a same-length message across the valid vectors. Nine of the 384 (position, bit) pairs of the key are never set in any vector key; two are caught by the 0x80 loop, and the other seven let a verifier that ignores exactly one of those bits pass the whole suite. The longest message the suite verifies is 201 bytes.

### Why it matters

No shipped code diverges today: the pinned verifier is correct and accepts every vector. What matters is coverage: a regression that ignores one of the seven uncovered key bits, or truncates messages at 201 bytes, would pass every check in the vector-driven test.
