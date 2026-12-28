# Recorded evidence — Add missing P-521 Schnorr vectors: key lengths, reserved bits, s high bits, secret key range, first-byte patterns, long messages

Question: Should the P-521 Schnorr vector suite and differential script add the missing negative and valid cases that currently let incorrect verifiers pass?

## FND-191435 — bip-p521-schnorr test-vectors.csv omits 64B, 65B, 133B keys and reserved bits 0x04..0x20

- Severity: **informational** · Reviews: 3
- Full record: [FND-191435](https://shrincs.review/findings/FND-191435/)

In bip-p521-schnorr/test-vectors.csv (23 rows), only 66B and 67B public keys appear (no 64B, 65B, or 133B SEC1 keys), and only reserved bits 0x02 (pk) and 0x40 (R) are tested (no 0x04, 0x08, 0x10, or 0x20), leaving 133B SEC1 rejection untested across both CSV and differential.py.

### What is happening

This finding concerns the P-521 packed66 Schnorr specification (`bip-p521-schnorr`), not SHRINCS itself. Across all 23 rows of `bip-p521-schnorr/test-vectors.csv` (lines 1-24; `gen_vectors.py`, lines 56-85), only one non-66-byte public key appears: a 67-byte compressed SEC1 key at index 19. Public keys of 64, 65, and 133 bytes (uncompressed or hybrid SEC1) are absent. Likewise, only two of the six reserved bits in `0x7E` are tested: `0x02` in the public key (index 6) and `0x40` in `R` (index 11); bits `0x04`, `0x08`, `0x10`, and `0x20` appear in zero rows.

### Why it matters

The underlying library parser (`eckey_impl.h`, lines 64-75) accepts 133-byte uncompressed and hybrid SEC1 public keys, and `differential.py` (lines 29-57) never varies key lengths. An independent implementation wrapping that parser that excludes only 67-byte keys or checks only reserved bits `0x02` and `0x40` passes all 23 CSV vectors while diverging on non-conforming inputs. Existing implementations enforce the full checks in code, so this is an informational conformance-vector gap.

## FND-191669 — bip-p521-schnorr test-vectors.csv never sets reserved bits 2 to 5 of byte 0 in pk or R

- Severity: **informational** · Reviews: 3
- Full record: [FND-191669](https://shrincs.review/findings/FND-191669/)

Across all 23 rows of bip-p521-schnorr/test-vectors.csv at bips 621d3bb8, only bit 1 (row 6, pk[0]=0x03) and bit 6 (row 11, R[0]=0x40) of the six reserved bits (0x7e) are ever set. A decoder masking byte 0 with 0x42 instead of 0x7e passes all 23 vectors and differential.py on mutated signatures.

### What is happening

Across all 23 rows of `bip-p521-schnorr/test-vectors.csv` at `bitcoin-hashstone/bips` `621d3bb8`, only two of the six reserved bits are ever set: bit 1 in row 6 (`pk[0] = 0x03`) and bit 6 in row 11 (`R[0] = 0x40`). No row sets bit 2, 3, 4, or 5 (`0x04`, `0x08`, `0x10`, `0x20`). A buggy decoder that checks `byte 0 & 0x42` instead of `& 0x7e` passes all 23 vectors, and also passes `differential.py` on mutated valid signatures because flipping bits 2..5 changes the challenge hash input while `x` extraction masks `byte 0 & 1`, causing verification to fail anyway.

### Why it matters

Yes. An independent implementation that checks only a subset of the reserved bits passes the entire shipped test-vector suite and differential harness, yet would accept freshly signed non-canonical encodings with bits 2..5 set, risking a consensus split.

## FND-193189 — bip-p521-schnorr vectors never set high bits of s, so a masking verifier passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-193189](https://shrincs.review/findings/FND-193189/)

All 23 rows of bip-p521-schnorr/test-vectors\.csv have s first byte only 0x00, 0x01 (s = n) or 0x02 (s + n); no row sets 0x80 or 0x04..0x40. reference.py rejects high-bit s through s >= N, but a verifier masking s to 521 bits passes all 23 rows and accepts 0x80 followed by a valid s.

### What is happening

Across the 23 rows of bip-p521-schnorr/test-vectors\.csv at the cited commit, byte 0 of s is 0x00 in 21 rows, 0x01 in the s = n row and 0x02 in the s + n row; no row sets 0x80 or any of 0x04 through 0x40 there. A verifier that masks the top seven bits of s to 521 bits and skips the comparison with n passes all 23 rows, because masking leaves the valid s of every row unchanged. It also accepts an otherwise valid signature whose s has bit 0x80 of its first byte set, which reference.py rejects through s at least n.

### Why it matters

An independent verifier that masks instead of range-checking passes the published vectors yet accepts a second encoding of every valid signature, which reference.py and libsecp521r1 reject. That is a concrete interoperability and consensus divergence on signature validity.

## FND-196453 — bip-p521-schnorr test-vectors.csv omits d = 1 and out-of-range secret-key rejection

- Severity: **informational** · Reviews: 3
- Full record: [FND-196453](https://shrincs.review/findings/FND-196453/)

bip-p521-schnorr test-vectors.csv has five signing rows (keys 3, random, n-1, two random), none d = 1, and no row rejects d = 0, d = n or d = 2^521 - 1. reference.py L117 enforces 1 <= d < n, differential.py L66 draws only 1..n-1, so a dropped range check passes every vector.

### What is happening

The published suite does not test that range. `gen_vectors.py` lines 38-44 use secret keys 3,
`det("P521/sk1", 66)`, `n-1`, `det("P521/sk2", 66)` and `det("P521/sk3", 66)`; lines 45-47 replace any
out-of-range key rather than emitting a negative row. `test-vectors.csv` has five TRUE signing rows
and eighteen FALSE rows with an empty secret key. No row uses `d = 1` or records rejection of `d = 0`,
`d = n` or `d = p`. `differential.py` lines 65-71 draw keys only from `randrange(1, N)` and `mutate()`
never changes the secret key.

### Why it matters

`reference.py` and the vendored library enforce the range today: `test_verify.c` lines 1181-1211 test
`0`, `n`, `n + 1`, `2^521` and `2^528 - 1` on six entry points. The gap is confined to the BIP suite:
an implementation that accepts `d = 0` or `d = n`, or rejects `d = 1`, passes all 23 CSV rows and
differential runs.

## FND-192146 — P-521 Schnorr vectors: no valid row has a public key starting 0x00 or an R starting 0x80

- Severity: **informational** · Reviews: 3
- Full record: [FND-192146](https://shrincs.review/findings/FND-192146/)

At 621d3bb8 the five valid rows of bip-p521-schnorr/test-vectors.csv miss two allowed first-byte role-patterns: no valid public key starts 0x00 and no valid R starts 0x80; gen_vectors.py asserts parity coverage only. One added valid row (secret key 1, zero aux, empty message) covers both.

### What is happening

The five valid rows (indices 0-4) carry public-key first bytes 0x81, 0x01, 0x80, 0x01, 0x80 and R first bytes 0x01, 0x00, 0x01, 0x81, 0x81. No valid row has a public key starting 0x00 (x below 2^520, even y) or an R starting 0x80 (x below 2^520, odd y). Both appear only on rows expected to fail, so a decoder mishandling either pattern matches every published expectation.

### Why it matters

A verifier reading the R parity from bit 0 instead of bit 7 whenever x is below 2^520 matches all 23 published rows, yet rejects valid signatures whose R starts 0x80. A verifier rejecting any public key whose first byte is 0x00 - conflating it with the all-zero x = 0 encoding - also matches all 23 rows and false-rejects about a quarter of valid keys.

## FND-195165 — No P-521 Schnorr vector has a message over 255 bytes, so the second length byte is untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-195165](https://shrincs.review/findings/FND-195165/)

The 23 CSV vectors include an empty message but none over 100 bytes, and the differential script uses at most 77 bytes, so every framed part is under 256 bytes and a length encoding that keeps only the low byte passes all of them while diverging at 6,000 bytes.

### What is happening

The empty case is covered, by the third vector. No vector, and no case
in the differential script, has a message over 255 bytes, so the length
bytes above the last one are always zero in every test. Writing only
the low byte of each length passes everything and still disagrees with
the text at 6,000 bytes.

### Why it matters

An implementation with that slip would accept and produce signatures
that conforming implementations reject for longer messages, and no
pinned test would show it. The text invites uses beyond a 32-byte
sighash, where such messages can occur.
