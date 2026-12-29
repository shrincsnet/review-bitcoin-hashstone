# Reproduction — Add P-521 Schnorr vectors that catch missing pk/R validation

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `bip-p521-schnorr/gen_vectors.py:72-78` (`Row 17 (L72-74, unrelated signature on pk = 0x00*66) vs Row 18 (L75-78, crafted s = e*d on r = 0x00*`) — FND-300085
- `bip-p521-schnorr/test-vectors.csv:1-24` (`23 P-521 Schnorr vectors (row 17 at L19, row 18 at L20)`) — FND-300085
- `bip-p521-schnorr.md:54-55` (`packed66 point encoding: infinity has no encoding, all-zero decodes to x = 0`) — FND-300085
- `bip-p521-schnorr.md:96-108` (`Verification rules and equivalent R' = s*G - e*P form`) — FND-300085
- `bip-p521-schnorr/differential.py:29-58` (`Single-field mutate() helper never pairs pk = 0x00*66 with crafted (r, s)`) — FND-300085
- `bip-tapscript-c2/test-vectors.json:127-128` (`Tapscript rows 125-126: pk = 0x00*66 with empty signature and another key's signature`) — FND-300085
- `src/test/data/p521_schnorr_vectors.json:1-21` (`19 node P-521 Schnorr vectors mirroring CSV rows 0-18 (row 17 at L19, row 18 at L20)`) — FND-300085
- `src/test/p521_tests.cpp:53-115` (`library_vectors and bip_vectors unit tests`) — FND-300085
- `bip-p521-schnorr/test-vectors.csv:1-24` (`23 conformance vectors: row 6 (L8, pk[0]=0x03) and row 11 (L13, R[0]=0x40) reuse row 1's s`) — FND-318587
- `bip-p521-schnorr.md:54-55` (`encode_point and decode_point: fails if enc[0] & 0x7e != 0`) — FND-318587
- `bip-p521-schnorr/gen_vectors.py:56-66` (`Row 6 (L60, pk[0] | 0x02) and Row 11 (L65, sig[0] | 0x40) keep good[1]'s s unchanged`) — FND-318587
- `bip-p521-schnorr.md:100-108` (`Verification steps 1-7 (raw r, pk in challenge at L104) and equivalent R' form (L108)`) — FND-318587
- `bip-p521-schnorr/reference.py:75-91` (`decode_point: b[0] & 0x7E guard and b[0] & 1 masking`) — FND-318587
- `bip-p521-schnorr/reference.py:139-149` (`verify: decodes pk and sig[:66], hashes raw sig[:66] and pubkey at L147`) — FND-318587
- `src/secp521r1/p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed: rejects (pub66[0] & 0x7eU) != 0 before masking & 0x01U`) — FND-318587
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:104-131` (`secp521r1_schnorrsig_verify: parses R via parse_packed, re-serializes P to pk_enc, hashes raw sig132`) — FND-318587
- `src/test/data/p521_schnorr_vectors.json:1-21` (`19 node P-521 Schnorr vectors copying CSV rows 0-18 including rows 6 and 11`) — FND-318587
- `bip-p521-schnorr/differential.py:29-40` (`mutate: flips byte-0 bits after signing without recomputing s`) — FND-318587

## Suggested fix for FND-300085

Add a negative vector pairing `pk = 0x00*66` with `r = encode_point(G)` and `s = 1` (and optionally `(0x00*66, 0x00*66, 0x00*66)`), expecting `FALSE`, in both the CSV and node JSON.

## Suggested fix for FND-318587

Keep rows 6 and 11 (which catch canonicalizing verifiers) and add freshly signed invalid rows in `gen_vectors.py` with `e` and `s` computed over non-canonical raw `pk` and `r` bytes, covering bits `0x02` and `0x40` alongside `0x04..0x20`.
