# Recorded evidence — Add unit test for MissingDataBehavior::FAIL in P-521 and SHRINCS signature checks

Question: Should CheckP521Signature and CheckShrincsSignature have a unit test proving they return false when transaction data is missing and the behavior is FAIL?

## FND-337076 — No unit test exercises the FAIL missing-data return of the P-521 and SHRINCS checks

- Severity: **informational** · Reviews: 2
- Full record: [FND-337076](https://shrincs.review/findings/FND-337076/)

At bitcoin-hashstone/bitcoin b469e9c9 no unit test builds a checker with MissingDataBehavior::FAIL and calls CheckP521Signature or CheckShrincsSignature; a flipped FAIL return passes every pinned test yet treats missing txdata as a valid signature.

### What is happening

This is about one implementation, not the SHRINCS scheme itself. No test under src/test constructs a signature checker with MissingDataBehavior::FAIL and calls CheckP521Signature or CheckShrincsSignature on a null or unready txdata. The only test use of FAIL is a direct SignatureHashSchnorr call with ready transaction data (src/test/script_tests.cpp, line 1705). The P-521 and SHRINCS tests either call the verifiers directly or build a checker with ASSERT_FAIL and ready data. The error code left unchanged on the null-txdata return is not fixed by any quoted text; the false result is.

### Why it matters

A checker changed to return true for missing transaction data under FAIL would treat the signature as valid instead of invalid, changing the result in the signing and PSBT callers that use FAIL, while every test under src/test still passes. The documented FAIL result is therefore left untested. This is an informational test-coverage defect in the implementation, not a defect in the current checker.
