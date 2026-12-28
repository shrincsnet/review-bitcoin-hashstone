# Recorded evidence — Add 0xc2 checksig vectors for unknown keys, empty keys, mixed-type CHECKSIGADD and reserved key bits

Question: Should the 0xc2 vectors cover unknown-type key hash types, CHECKSIGVERIFY with odd key lengths, four-key CHECKSIGADD and P-521 reserved-bit and x=0 decoding?

## FND-198999 — No 0xc2 vector or test ends an unknown-type key's signature in an undefined hash type

- Severity: **informational** · Reviews: 3
- Full record: [FND-198999](https://shrincs.review/findings/FND-198999/)

Every non-empty signature checked against an unknown-type key in both pinned vector files and PR 7 tests ends in 0x01; none ends in 0x00, 0x04, 0x80, 0x84 or 0xff, so a verifier that reads a trailing hash_type for unknown keys passes them all.

### What is happening

No stored vector in bip-tapscript-c2/test-vectors.json or in pq_script_assets.json, and no
deterministic test, gives an unknown-type key a non-empty signature whose last byte
is 0x00, 0x04, 0x80, 0x84 or 0xff. Every such signature ends in 0x01. The interpreter follows step 4
and reads no hash type for these keys. A verifier that read a trailing byte as hash_type for
unknown keys would reject them, while every stored vector passes.

### Why it matters

The shared vectors are what independent implementations check against. With only 0x01 endings they
cannot show whether an implementation reads a hash type for an unknown key, so a later soft fork
that defines such a key type could be refused. A vector of this kind, expected satisfied, would
distinguish the two behaviours at once.

## FND-202394 — 0xc2 CHECKSIGVERIFY has no 49-byte unknown-key or 0-byte empty-key vector

- Severity: **informational** · Reviews: 3
- Full record: [FND-202394](https://shrincs.review/findings/FND-202394/)

No pinned 0xc2 vector, functional test or fuzz target pairs a 49-byte unknown-key or 0-byte empty-key push with OP_CHECKSIGVERIFY; every VERIFY fixture uses 32-, 33-, 48- or 66-byte keys, and empty signatures under VERIFY are tested only with 48-byte SHRINCS keys.

### What is happening

No pinned 0xc2 test runs a 49-byte unknown-type key or a 0-byte empty key through OP_CHECKSIGVERIFY. The shared fixture and the BIP test vectors pair both lengths only with OP_CHECKSIG or OP_CHECKSIGADD; VERIFY rows use 32-, 48- or 66-byte keys, the functional test's VERIFY cases use a SHRINCS key or a 33-byte drain key, the script unit test has no 0xc2 execution case, and the generic fuzz target only compares two runs of the same verifier.

### Why it matters

A verifier that mis-handles the unknown-key or empty-key rule only under OP_CHECKSIGVERIFY would pass every existing row: the 49-byte empty-signature row is tested only under OP_CHECKSIG, the empty-key rows only under OP_CHECKSIG, and the VERIFY empty-signature rows only with 48- or 66-byte keys. The exact CHECKSIGVERIFY error is a Core reporting choice, not a specification requirement; rejection is the required outcome.

## FND-199354 — Shared 0xc2 vectors omit four-key OP_CHECKSIGADD across all four key types

- Severity: **informational** · Reviews: 3
- Full record: [FND-199354](https://shrincs.review/findings/FND-199354/)

The 168-entry script-asset file has no OP_CHECKSIGADD script mixing 32-byte, 48-byte, 66-byte and unknown keys, and no mixed-type vector with empty signatures or an exact combined budget; the 200-entry draft vector file adds a three-type 2-of-3 but still omits the unknown type and four-key scripts.

### What is happening

This is about the reference implementation's test vectors, not the scheme itself. src/test/data/pq_script_assets.json has 168 entries and none combine all four key types in an OP_CHECKSIGADD script or have empty signatures on a mix of types. Its only mixed-type OP_CHECKSIGADD test vectors pair 48-byte with 32-byte keys (103) and 66-byte with 32-byte keys (109). bip-tapscript-c2/test-vectors.json test vectors 190-196 mix three types but omit the unknown type, and no pinned test-vector file has a script with four keys.

### Why it matters

An implementation can pass the test vectors in the asset file while mis-ordering the empty-signature and unknown-key steps or mis-summing sigops cost and the n counter when all four types share one OP_CHECKSIGADD chain. No mixed-type test vector tests an exact combined budget.

## FND-187587 — The 200 tapscript-c2 entries test only bit 1 of the reserved mask and do not pin x = 0 decoding

- Severity: **informational** · Reviews: 3
- Full record: [FND-187587](https://shrincs.review/findings/FND-187587/)

In bip-tapscript-c2's 200 entries the only reserved enc[0] bit set is bit 1 (key 0x82, entries 119-120): no key or signature sets bits 6-2, so a decoder testing enc[0] & 0x02 passes all 200. Entries 125-126 name an x = 0 key, but neither fails differently under one that rejects it.

### What is happening

Only one of six reserved bits is exercised. The 59 entries whose leaf pushes a 66-byte value carry 11 distinct keys; the only reserved-bit key is 0x8274... in entries 119-120, bit 1 only. None of the 51 signature items (132 or 133 bytes) has one, and bits 6 to 2 never appear. A decoder testing enc[0] & 0x02 matches all 200. Entries 125-126 name the all-zero key, but 125's empty signature never reaches CheckP521Signature, and 126 gives the same error if that key is rejected.

### Why it matters

So the 0x7e mask and the all-zero decoding rest on prose alone: a decoder checking only bit 1, or rejecting x = 0, passes all 200. The node's own unit vectors test the reserved bit only in a key's bit 1 and assert x = 0 by parsing directly; this file is the BIP's own.
