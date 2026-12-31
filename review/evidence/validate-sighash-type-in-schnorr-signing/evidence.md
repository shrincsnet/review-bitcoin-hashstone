# Recorded evidence — Reject out-of-range sighash_type in Schnorr signing

Question: Should SignOptions.sighash_type be validated as a single byte before it is narrowed in Schnorr hashing and signature creation?

## FND-368688 — SignOptions int sighash_type narrows in hash but appends low byte

- Severity: **low** · Reviews: 4
- Full record: [FND-368688](https://shrincs.review/findings/FND-368688/)

With SignOptions.sighash_type=0x100, ComputeSchnorrSignatureHash passes the int to uint8_t SignatureHashSchnorr (accepts 0x00), while CreateSchnorrSig sees nonzero and appends 0x00, returning a 65-byte signature that CheckSchnorrSignature rejects.

### What is happening

For an out-of-range value such as `0x100`, the call to `SignatureHashSchnorr` narrows the int to `0x00`, which the digest function accepts (`hash_type <= 0x03`, `src/script/interpreter.cpp` lines 1631-1635). The signer sees a nonzero int and appends its low byte `0x00`, producing a 65-byte signature whose final byte is `SIGHASH_DEFAULT`. `CheckSchnorrSignature` rejects a 65-byte signature whose last byte is zero with `SCRIPT_ERR_SCHNORR_SIG_HASHTYPE` (`src/script/interpreter.cpp` lines 1865-1873). Thus the signer returns true for a signature the verifier rejects.

### Why it matters

No current in-tree RPC or PSBT path supplies an out-of-range value; those paths validate or default sighash strings and compare PSBT fields. The defect is an edge-case signing API inconsistency: a direct caller passing an unvalidated int gets true and an unusable signature instead of rejection, so porting or embedding the creator can silently produce a witness signature that never validates.
