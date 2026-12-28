# Recorded evidence — Make SHRINCS and P-521 unit tests reject malformed hex in vector files

Question: Should the test loaders fail on malformed hex instead of silently decoding it as empty bytes?

## FND-196025 — SHRINCS and P-521 unit tests read malformed hex as empty, so a bad key or signature on an invalid row passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-196025](https://shrincs.review/findings/FND-196025/)

At b469e9c9, shrincs_tests.cpp L35-38 and p521_tests.cpp L38-39 use node ParseHex, which gives empty bytes on an unpaired digit or a non-hex pair. Such text in a pubkey or sig on any of the 13 SHRINCS or 14 P-521 invalid rows, or in an already-empty msg or ctx, passes all checks in both files.

### What is happening

This concerns the two test files, not SHRINCS. Such text in a pubkey or sig on any of the 13 invalid SHRINCS or 14 invalid P-521 rows becomes empty, is rejected on length, and every check in both files passes, though the row no longer tests the case its comment names. Such text in an already-empty msg or ctx (24 of 31 valid and 10 invalid SHRINCS rows, 1 of 5 valid P-521 rows) gives the same bytes. Caught: a malformed msg on an invalid P-521 row (count at line 116), and a malformed ctx on the two "other context" SHRINCS rows, which then become valid.

### Why it matters

Every stored value is well-formed today. The gap is damage the tests would not detect: a row's intended rejection, such as leaf index out of range or s = n, could silently become an empty-input rejection. Signature verdicts are unaffected.
