# Changes and sources — Flip every key bit and test long messages in SHRINCS vector test

The test flips only bit 7 of the key and appends a single message byte, leaving seven bit positions and long messages untested. Extend the mutation loop and add a long-message case.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Mutate all eight bits of every public key byte rather than only 0x80, and check that a message extended by 300 bytes is rejected. | [FND-330654](https://shrincs.review/findings/FND-330654/) |