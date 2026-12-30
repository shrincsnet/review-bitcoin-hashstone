# Recorded evidence — Add unit test for ECDSA signature-cache entry inputs

Question: Should a unit test confirm that the ECDSA signature-cache entry depends independently on the sighash, public key and signature?

## FND-338436 — No ECDSA signature-cache test varies sighash, public key and signature independently

- Severity: **informational** · Reviews: 3
- Full record: [FND-338436](https://shrincs.review/findings/FND-338436/)

The entry hashes the ECDSA sighash, public key and signature, but no pinned test calls ComputeEntryECDSA or varies one input and checks the entry or a miss. Removing the sighash or public key write leaves pinned tests passing while a changed field can hit a stored entry and skip verification.

### What is happening

This is about the node's signature-cache tests, not the SHRINCS scheme. No listed test calls ComputeEntryECDSA or compares ECDSA entries whose sighash, public key or signature alone differ. The P-521 and SHRINCS tests do so; the other listed cache users run with storing disabled, and the same-commit fuzz target creates a fresh cache for one discarded check.

### Why it matters

A version of ComputeEntryECDSA that omits the sighash or public key from the hash would pass the listed tests. An entry stored for one valid signature would then be returned for a check with a changed field, so the checker would answer true without verifying, and an invalid signature, key or sighash could be accepted. The current code contains all three writes; the gap is an undetected regression.
