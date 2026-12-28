# Recorded evidence — Test SignatureSize for all 256 SHRINCS indicator bytes

Question: Should the unit tests verify SignatureSize across every indicator byte instead of only a sampled 22 of 255 stateful indicators?

## FND-201828 — No test checks SignatureSize inside 548 to 4615 for every stateful indicator

- Severity: **informational** · Reviews: 3
- Full record: [FND-201828](https://shrincs.review/findings/FND-201828/)

No hashstone test or static_assert checks SignatureSize for all 255 stateful indicators. The static_asserts fix only the 548 and 4615 endpoint formulas; positive checks cover 22 stateful indicators across the unit test, shrincs_vectors.json and pq_script_assets.json, leaving 233 unchecked.

### What is happening

This is about the implementation's test suite, not about SHRINCS itself. No test or static_assert checks every stateful indicator. The static_asserts at src/crypto/shrincs.cpp, lines 54-55, check only the endpoint formulas 548 and 4615. The signature_size test at src/test/shrincs_tests.cpp, lines 96-110, checks 13 stateful table entries plus 5 from valid shrincs_vectors.json rows. Success rows of pq_script_assets.json add 4, giving 22 of 255 stateful indicators positively checked and 233 unchecked. The malformed_input loop at lines 112-126 reaches 7 only with rejection checks.

### Why it matters

A wrong SignatureSize confined to an unchecked indicator passes every test while violating the 548 to 4615 window. No test uses indicator 100, so returning 547 there passes all existing checks yet rejects valid signatures at that indicator. The current implementation is correct for all 255 stateful indicators, so this is a test-coverage gap.
