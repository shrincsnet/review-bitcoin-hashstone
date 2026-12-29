# Reproduction — Fix sigcache SHRINCS key-size abort and Cuckoo epoch size overflow

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/sigcache.cpp`

## Cited source locations

- `src/script/sigcache.cpp:69-76` (`SignatureCache::ComputeEntryShrincs assert on pubkey.size() == shrincs::PUBKEY_SIZE at L73`) — FND-286504
- `src/script/sigcache.cpp:113-121` (`CachingTransactionSignatureChecker::VerifyShrincsSignature calls ComputeEntryShrincs before base ver`) — FND-286504
- `src/script/sigcache.h:75-82` (`Public CachingTransactionSignatureChecker::VerifyShrincsSignature override`) — FND-286504
- `src/script/interpreter.cpp:1823-1828` (`GenericTransactionSignatureChecker::VerifyShrincsSignature forwards to shrincs::Verify`) — FND-286504
- `src/script/interpreter.cpp:1906-1928` (`CheckShrincsSignature caller size gate before VerifyShrincsSignature`) — FND-286504
- `src/script/interpreter.h:361-362` (`Protected virtual VerifyShrincsSignature declaration`) — FND-286504
- `src/crypto/shrincs.h:24-56` (`PUBKEY_SIZE 48 and shrincs::Verify malformed-input rejection contract`) — FND-286504
- `src/crypto/shrincs.cpp:343-350` (`shrincs::Verify non-aborting pubkey.size() != PUBKEY_SIZE guard`) — FND-286504
- `src/test/shrincs_tests.cpp:135-189` (`shrincs_signature_cache unit test calls VerifyShrincsSignature only with 48-byte pubkey`) — FND-286504
- `src/script/sigcache.h:48-53` — FND-272571
- `src/script/sigcache.cpp:23-46` — FND-272571
- `src/validation.cpp:2029-2043` — FND-272571

## Suggested fix for FND-286504

Check that the public key has 48 bytes at the start of `CachingTransactionSignatureChecker::VerifyShrincsSignature` and return false on mismatch before calling `ComputeEntryShrincs`, or enforce the size check with a non-aborting error return.

## Suggested fix for FND-272571

Compute the product in 64-bit before dividing by 100, or cap the requested slot count below 95,443,718, so epoch_size stays 45% of size. Add a unit check at the 95,443,718-slot boundary.
