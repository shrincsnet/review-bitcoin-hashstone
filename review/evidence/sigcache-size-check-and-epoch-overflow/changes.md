# Changes and sources — Fix sigcache SHRINCS key-size abort and Cuckoo epoch size overflow

CachingTransactionSignatureChecker::VerifyShrincsSignature asserts on a non-48-byte key where the base verifier returns false. The Cuckoo epoch_size calculation `(45 * size) / 100` wraps modulo 2^32 above about 95.4M slots, so entries age thousands of times too early.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sigcache.cpp` | Return false for a SHRINCS public key that is not 48 bytes before computing the cache entry, so the caching checker no longer aborts where the base checker returns false. | [FND-286504](https://shrincs.review/findings/FND-286504/) |