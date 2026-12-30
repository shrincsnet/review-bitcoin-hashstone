# Recorded evidence — Strengthen script asset vectors for P2MR push form, 2SWAP/2ROT, and P-521 R parity

Question: Should pq_script_assets.json include rows that fail when OP_PUSHDATA1 P2MR outputs, 2SWAP/2ROT, or flipped R parity are handled incorrectly?

## FND-330643 — pq_script_assets.json has no row spending a P2MR output pushed with OP_PUSHDATA1

- Severity: **informational** · Reviews: 3
- Full record: [FND-330643](https://shrincs.review/findings/FND-330643/)

No row of pq_script_assets.json spends a P2MR output whose 32-byte witness program is pushed with OP_PUSHDATA1 (35 bytes); every scriptPubKey is the minimal 34-byte form, so IsWitnessProgram second-byte-plus-two rule is unpinned: a generic push parser would call the form P2MR and pass every row.

### What is happening

This concerns the shared vector file, not the scheme. No row verifies that OP_2 OP_PUSHDATA1 0x20 followed by 32 bytes — the 35-byte non-minimal encoding of a P2MR output — fails IsWitnessProgram: the census found no non-minimal scriptPubKey in the file, every spent P2MR prevout being the 34-byte minimal form.

### Why it matters

IsWitnessProgram compares the second byte plus two against the script size, so only the layout OP_2 followed by a 0x20 length byte and 32 data bytes qualifies; in the 35-byte form the second byte is 0x4c and 0x4c plus two is 78, not 35. A generic push parser would read OP_PUSHDATA1 as a length operand and classify the same output as a witness version 2 program, and no vector or test in the corpus distinguishes the two readings.

## FND-334766 — c2/2swap and c2/2rot in the shared script assets pass with the opcode doing nothing

- Severity: **informational** · Reviews: 1
- Full record: [FND-334766](https://shrincs.review/findings/FND-334766/)

Both entries drop every item but one and every item they carry is truthy, so a 2SWAP or 2ROT that moves nothing still verifies: all 24 and all 720 output arrangements pass. Distinct one-byte items plus a comparison discriminate; measured on the pinned interpreter.

### What is happening

Neither entry can fail for the opcode it names. The drops leave only the bottom item, and every item is true: the short ones are the byte 1, and the 600-byte one is true because its first non-zero byte is the 1 at offset one. Every arrangement passes, all 24 for one entry and all 720 for the other. A 2SWAP or 2ROT that moves nothing, or reverses the pair, verifies.

### Why it matters

These are the only entries where the two opcodes meet an element above the shared threshold, so an implementation that gets them wrong keeps every stored verdict, including a new stack implementation reading a pass as evidence of the move. The same entries sit in the accompanying specification's vector file.

## FND-331652 — Shared P-521 script vectors never sign over a flipped R parity bit

- Severity: **informational** · Reviews: 2
- Full record: [FND-331652](https://shrincs.review/findings/FND-331652/)

No failure row in pq_script_assets.json flips only R's parity; row 152 flips P. An x-only final comparison passes all 168 rows yet accepts a re-signed flipped-R signature that full-point verification rejects.

### What is happening

This concerns the shared script vectors, not SHRINCS itself. src/test/data/pq_script_assets.json has 168 rows. Row 152 (lines 7153-7173) is the only parity flip and it flips the public key P, not signature nonce R. No failure row flips only bit 7 of R while keeping P, s and the digest: no pair differs only in sig[0] ^ 0x80, and the published-key rows contain no honest signature with only that bit changed. The discriminating row is also not such a stale-s flip, since hashing raw r changes e; it is a re-signed flipped-R signature, r = encode_point(−k·G), s = k + e·d mod n. None exists.

### Why it matters

A verifier modeled on BIP340 that compares only x(s·G − e·P) with x(R) passes all 168 rows and the replay in pq_script_assets_tests.cpp, yet accepts the re-signed flipped-R signature that step 6 rejects. The current implementation compares full points, so no current divergence is claimed.
