# Reproduction — Flip every key bit and test long messages in SHRINCS vector test

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/test/shrincs_tests.cpp:24-77` (`reference_vectors: exact-verdict check L34, invalid-vector skip L35, signature byte-flip loop L44-49`) — FND-330654
- `src/test/data/shrincs_vectors.json:1-353` (`all 44 vectors: 31 valid (messages of 0, 32 and 200 bytes), 13 invalid; no key sets any of the 9 nev`) — FND-330654
- `src/crypto/shrincs.cpp:343-387` (`Verify: key split into pk_seed, sl_root, sf_root L347-349 (all 48 bytes used); stateful message and `) — FND-330654
- `src/test/shrincs_tests.cpp:30-83` (`reference_vectors (PR 7 revision): exact-verdict check L40, invalid-vector skip L41, signature byte-`) — FND-330654
- `src/test/shrincs_tests.cpp:134-189` (`shrincs_signature_cache: hardcoded key L138-139, the one accepting Verify call L175, sighash and key`) — FND-330654
- `src/script/sigcache.cpp:113-121` (`CachingTransactionSignatureChecker::VerifyShrincsSignature: entry computed without verifying L116, d`) — FND-330654
- `src/script/interpreter.cpp:1824-1828` (`GenericTransactionSignatureChecker::VerifyShrincsSignature calls shrincs::Verify with the context bi`) — FND-330654

## Suggested fix for FND-330654

Extend the mutation loop to flip one bit of each key byte for every bit position from 0x01 through 0x80, and add at least one test case with a message longer than 201 bytes. Both are small changes to the test file.
