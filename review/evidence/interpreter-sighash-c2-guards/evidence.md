# Recorded evidence — Harden SignatureHash against key_version misuse and a cross-sigversion cache hit

Question: Should SignatureHashSchnorr assert key_version == 0 for TAPSCRIPT, and should SigHashCache avoid returning a WITNESS_V0 midstate to a TAPSCRIPT_C2 call?

## FND-186932 — SignatureHashSchnorr omits key_version zero guard for TAPSCRIPT despite SHRINCS/P-521 leaf 0xc2

- Severity: **low** · Reviews: 3
- Full record: [FND-186932](https://shrincs.review/findings/FND-186932/)

PR 7 src/script/interpreter.cpp merges SigVersion::TAPSCRIPT with TAPSCRIPT_C2 (leaf 0xc2, SHRINCS/P-521 keys) and drops the assert(key_version == 0) present in the net-node reference. Leaf 0xc0 cannot pass a nonzero key_version today, but the helper accepts and serializes one on a direct call.

### What is happening

This is about one implementation. The function merges SigVersion::TAPSCRIPT with SigVersion::TAPSCRIPT_C2 and does not assert key_version == 0 for SigVersion::TAPSCRIPT before line 1681, although the reference implementation of the same function asserts it at interpreter.cpp, lines 1606-1613. A direct call with SigVersion::TAPSCRIPT and a non-zero key_version is accepted and serializes that byte, changing the signature message. Leaf execution of version 0xc0 does not reach that state today: lines 2136-2139 map 0xc0 to SigVersion::TAPSCRIPT, lines 379-380 recognize 48- and 66-byte keys only under SigVersion::TAPSCRIPT_C2, and the checkers at lines 1886 and 1908 assert that version.

### Why it matters

The guarantee that a version 0xc0 signature message always carries key_version 0 rests on every caller passing the default, not on SignatureHashSchnorr. A later or non-consensus caller that sets another value gets a digest that BIP 342 does not define for version 0xc0.

## FND-189226 — SigHashCache returns a WITNESS_V0 midstate to a TAPSCRIPT_C2 SignatureHash call

- Severity: **low** · Reviews: 3
- Full record: [FND-189226](https://shrincs.review/findings/FND-189226/)

In src/script/interpreter.cpp, SigHashCache::CacheIndex (L1694-1701) and Load (L1703-1713) key entries only by hash-type flags and scriptCode; a cache reused from a WITNESS_V0 call returns its midstate to a direct TAPSCRIPT_C2 SignatureHash call (L1739-1743) with the same scriptCode and hash type.

### What is happening

This is about bitcoin-hashstone's 0xc2 leaf branch, not SHRINCS. `SigVersion::TAPSCRIPT_C2` (`src/script/interpreter.h` lines 209–216) is a fourth version value. A single `GenericTransactionSignatureChecker` owns one `SigHashCache` (interpreter.h line 355) used by every `CheckECDSASignature` call (interpreter.cpp line 1847). If it first verifies a WITNESS_V0 signature and is then called directly with TAPSCRIPT_C2 on the same script code and hash type, the cache load at line 1739 succeeds and returns the stored WITNESS_V0 digest instead of computing a new one.

### Why it matters

No current consensus path calls `CheckECDSASignature` with TAPSCRIPT_C2, so the reachable effect is a direct-call edge of the missing version guard already reported for the same entry point. Still, the cache key's stated invariant covers only two versions, and a fix that only added a branch after the cache lookup would leave the wrong midstate served.
