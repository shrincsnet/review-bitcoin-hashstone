# Recorded evidence — Fix sigcache SHRINCS key-size abort and Cuckoo epoch size overflow

Question: Should the signature cache return false for a wrong-sized SHRINCS key instead of aborting, and compute the Cuckoo epoch size without 32-bit wraparound?

## FND-286504 — Caching SHRINCS verifier aborts on a key size mismatch where the base verifier returns false

- Severity: **low** · Reviews: 3
- Full record: [FND-286504](https://shrincs.review/findings/FND-286504/)

At bitcoin-hashstone/bitcoin b469e9c9, base VerifyShrincsSignature forwards to shrincs::Verify, which returns false unless pubkey is 48 bytes. The public caching override calls ComputeEntryShrincs first, whose assert at line 73 of src/script/sigcache.cpp aborts on any other key length.

### What is happening

This is about one implementation, the Bitcoin node signature-cache checker. The public caching override `CachingTransactionSignatureChecker::VerifyShrincsSignature` in `src/script/sigcache.cpp` (lines 113-121) calls `SignatureCache::ComputeEntryShrincs` before calling the base verifier. That entry function enforces the 48-byte key length only with an assertion at line 73, so a direct call with a 0-, 47-, or 49-byte public key aborts in assertions-enabled builds instead of returning false.

### Why it matters

A direct caller or unit test passing a wrong-length public key to the public caching override terminates on an assertion failure while the base interface returns false. Every in-tree script path checks for a 48-byte key first, so consensus validation is unaffected.

## FND-272571 — Cuckoo epoch size wraps above 95,443,718 slots and ages entries early

- Severity: **low** · Reviews: 3
- Full record: [FND-272571](https://shrincs.review/findings/FND-272571/)

At -maxsigcachesize=5826, each Cuckoo cache gets 95,453,184 slots; (45 * size) / 100 wraps modulo 2^32 to 4,259 instead of 42,953,932. The stated 45% epoch size becomes 0.0045%, so a full-table scan runs about every 4,259 inserts and entries age thousands of times sooner.

### What is happening

This is an implementation defect in the Cuckoo cache used by the signature cache, not a rule of the signature scheme. The product 45 * size is 32-bit unsigned arithmetic. At 95,443,718 slots it first wraps modulo 2^32 to 14, so epoch_size becomes 1. At -maxsigcachesize=5826, each cache gets 95,453,184 slots; the wrapped product is 425,984, giving epoch_size 4,259 instead of 42,953,932, or 0.0045% of the table instead of 45%.

### Why it matters

An operator who sets -maxsigcachesize=5826 or more gets a multi-gigabyte cache with an epoch size thousands of times smaller than the stated 45%. The epoch scan walks all 95,453,184 slots roughly every 4,259 insertions instead of 42,953,932, and entries two epochs old become discardable after about 8,518 insertions instead of about 85,907,864. Cached P-521 and SHRINCS results lose the intended working set and are re-verified much sooner. Consensus validity and cache soundness are unchanged; the cost is wasted memory and re-verification.
