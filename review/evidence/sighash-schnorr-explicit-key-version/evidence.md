# Recorded evidence — Require explicit key_version for 0xc2 in SignatureHashSchnorr

Question: Should SignatureHashSchnorr stop defaulting key_version to 0 for 0xc2 leaves?

## FND-335140 — SignatureHashSchnorr accepts default key_version 0 for 48/66-byte 0xc2 keys unchecked

- Severity: **low** · Reviews: 2
- Full record: [FND-335140](https://shrincs.review/findings/FND-335140/)

At hashstone PR 7, SignatureHashSchnorr defaults key_version to 0 (interpreter.h L344) and writes it for TAPSCRIPT_C2 (interpreter.cpp L1681) with no check tying it to key size; a 48-byte SHRINCS caller omitting it gets the 32-byte-key message. No pinned caller does; low interface defect.

### What is happening

This is about one implementation. The helper accepts leaf version 0xc2 without checking key_version against the key type and receives no key length. Called with the default for a 48- or 66-byte key, it returns the message carrying 0x00, the value assigned only to 32-byte keys. No assertion ties the argument to key size or leaf version; pinned verification callers pass the explicit values and no pinned signing path builds 0xc2 signatures.

### Why it matters

A signer or wallet that builds a 0xc2 signature through this helper and omits the argument receives the 0x00 message and produces a signature that no verifier using the key-type value accepts. Pinned callers pass the correct values, so consensus and existing tests are unaffected; a future or external signer is exposed.
