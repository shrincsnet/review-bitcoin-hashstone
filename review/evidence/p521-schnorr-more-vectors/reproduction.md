# Reproduction — Add missing P-521 Schnorr vectors: key lengths, reserved bits, s high bits, secret key range, first-byte patterns, long messages

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`

## Cited source locations

- `bip-p521-schnorr/gen_vectors.py:56-85` (`negative test vector generation`) — FND-191435
- `bip-p521-schnorr/test-vectors.csv:1-24` (`23 conformance test vectors`) — FND-191435
- `bip-p521-schnorr/reference.py:75-82` (`decode_point`) — FND-191435
- `bip-p521-schnorr/differential.py:29-57` (`mutate`) — FND-191435
- `src/secp521r1/p521/src/eckey_impl.h:23-75` (`p521_eckey_pubkey_parse`) — FND-191435
- `src/test/p521_tests.cpp:103-116` (`bip_vectors`) — FND-191435
- `bip-p521-schnorr/test-vectors.csv:1-24` (`All 23 vectors: only row 6 (bit 1) and row 11 (bit 6) set reserved bits`) — FND-191669
- `bip-p521-schnorr/reference.py:75-82` (`decode_point: b[0] & 0x7E check and b[0] & 1 x-extraction`) — FND-191669
- `bip-p521-schnorr/differential.py:29-40` (`mutate: flips bits of existing valid signatures rather than signing non-canonical encodings`) — FND-191669
- `src/secp521r1/p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed: (pub66[0] & 0x7eU) != 0 check`) — FND-191669
- `bip-p521-schnorr/test-vectors.csv:1-24` — FND-193189
- `bip-p521-schnorr/reference.py:139-149` — FND-193189
- `bip-p521-schnorr/gen_vectors.py:56-84` — FND-193189
- `bip-p521-schnorr.md:100-105` — FND-193189
- `bip-p521-schnorr.md:159-176` — FND-193189
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:104-131` — FND-193189
- `src/secp521r1/p521/src/scalar_impl.h:209-224` — FND-193189
- `src/script/p521.cpp:23-32` — FND-193189
- `bip-p521-schnorr/gen_vectors.py:38-50` (`signing cases, range coercion and add()`) — FND-196453
- `bip-p521-schnorr/test-vectors.csv:1-24` (`23 published vectors and header`) — FND-196453
- `bip-p521-schnorr/reference.py:115-119` (`pubkey_gen secret-key range check`) — FND-196453
- `bip-p521-schnorr/differential.py:63-71` (`key generation loop in main()`) — FND-196453
- `bip-p521-schnorr.md:62-69` (`public key generation and secret-key range`) — FND-196453
- `bip-p521-schnorr.md:156-158` (`stated coverage of valid signatures and absent zero nonce`) — FND-196453
- `src/secp521r1/p521/src/test_verify.c:1181-1214` (`bad_keys out-of-range secret-key checks`) — FND-196453
- `bip-p521-schnorr/test-vectors.csv:1-24` (`23 rows; valid rows 0-4 first bytes pk 81,01,80,01,80 / R 01,00,01,81,81`) — FND-192146
- `bip-p521-schnorr/gen_vectors.py:38-54` (`five valid cases (L38-44) and the parity-only coverage asserts (L52-54)`) — FND-192146
- `bip-p521-schnorr.md:54-58` (`first byte 0x00/0x01/0x80/0x81: bit 7 parity, bit 0 top bit of x`) — FND-192146
- `bip-p521-schnorr.md:153-158` (`vector coverage claim: both parities, no first-byte enumeration`) — FND-192146
- `src/test/data/p521_schnorr_vectors.json:2-20` (`19 node rows repeating CSV rows 0-18; same five valid rows, same gap`) — FND-192146
- `bip-p521-schnorr.md:53-56` (`u64, frame and expand; an empty part contributes eight zero bytes`) — FND-195165
- `bip-p521-schnorr/test-vectors.csv:1-24` (`the 23 vectors; messages of 0, 1, 32 and 100 bytes, none over 255`) — FND-195165
- `bip-p521-schnorr/gen_vectors.py:38-44` (`the five valid messages, including empty and 100-byte`) — FND-195165
- `bip-p521-schnorr/differential.py:60-72` (`differential message lengths 0, 1, 32 and 77 bytes`) — FND-195165
- `src/test/data/p521_schnorr_vectors.json:1-21` (`the 19-row JSON copy; messages of 0, 1, 32 and 100 bytes`) — FND-195165

## Suggested fix for FND-191435

Add negative rows to `bip-p521-schnorr/gen_vectors.py` (and regenerate `bip-p521-schnorr/test-vectors.csv`) covering 64-byte, 65-byte, and 133-byte uncompressed SEC1 public keys as well as reserved bits `0x04`, `0x08`, `0x10`, and `0x20`.

## Suggested fix for FND-191669

Add negative test vectors to `bip-p521-schnorr/test-vectors.csv` (and `gen_vectors.py`) with freshly signed signatures where each of bits 2, 3, 4, and 5 is individually set in `pk[0]` and in `R[0]`.

## Suggested fix for FND-193189

Add an invalid row to bip-p521-schnorr/test-vectors\.csv, emitted by gen_vectors.py, whose s is a valid s with bit 0x80 of its first byte set (for example 0x80 followed by the remaining 65 bytes of row 0's s), and name the high-bit case in the invalid-case list at lines 159-176.

## Suggested fix for FND-196453

Add negative rows to `gen_vectors.py` for `d = 0`, `d = 1`, `d = n` and `d = 2^521 - 1`, regenerate
`test-vectors.csv`, and add a fixed key sequence including `d = 1` and one out-of-range key to
`differential.py`.

## Suggested fix for FND-192146

Add one valid row: secret key 1 (public key = the generator, first byte 0x00; row 2 lists its negation, first byte 0x80), zero auxiliary data, empty message - the R starts 0x80 on the first (key, auxiliary) pair tried. Strengthen the parity asserts to all four first-byte values in both roles and extend the coverage sentence.

## Suggested fix for FND-195165

Add one valid vector with a message over 255 bytes, for example 6,000
bytes, or add such a length to the differential script, so the second
length byte is exercised.
