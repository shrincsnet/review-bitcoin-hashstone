# Recorded evidence — Add P-521 Schnorr vectors for flipped R parity and wrong key/signature lengths

Question: Should the P-521 Schnorr test vectors and differential harness cover a signature over a flipped R parity bit and the length-changing key/signature cases that currently go untested?

## FND-319083 — No P-521 Schnorr vector signs over a flipped R parity bit, so an x-only check of sG - eP passes all 23 rows

- Severity: **informational** · Reviews: 3
- Full record: [FND-319083](https://shrincs.review/findings/FND-319083/)

Row 10 of bip-p521-schnorr/test-vectors.csv flips R's parity bit but keeps row 1's s, so the challenge changes and it fails anyway. A verifier comparing only x(sG - eP) with x(R) passes all 23 rows yet accepts r = encode(-kG), s = k + e*d, which Verification step 6 rejects.

### What is happening

This concerns the P-521 Schnorr draft's vectors, not SHRINCS. Row 10 flips the parity bit of row 1's r but keeps row 1's s. The challenge e hashes r, so it changes and the row fails whatever a verifier does with parity. No row signs over a flipped r. A verifier that only checks that R' and R share an x coordinate passes all 23 rows, yet accepts a signature whose r encodes −R', which the text rejects. Any key holder can make one; the five valid rows publish their keys.

### Why it matters

reference.py, the node's Python copy and libsecp521r1 compare full points, and the bitcoin-hashstone node rejects such a spend, so nothing deviates today. BIP340, which the draft follows, has a vector for exactly this check (index 6, R with odd y). A BIP340 port that drops the even-y test but keeps the x comparison would pass every row here.

## FND-319665 — P-521 Schnorr differential.py keeps key and signature lengths fixed at 66 and 132 bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-319665](https://shrincs.review/findings/FND-319665/)

In bip-p521-schnorr/differential.py, every case has a 66-byte key and 132-byte signature and test-vectors.csv is not replayed, so an external libsecp521r1 C verifier omitting caller-side length guards accepts 67B/133B SEC1 keys and >132B prefix-valid signatures with 0 mismatches.

### What is happening

This concerns the P-521 Schnorr `differential.py` test script, not the SHRINCS signature scheme. All nine branches of `mutate` in `bip-p521-schnorr/differential.py`, lines 29-57, modify keys and signatures strictly in place, and `main`, lines 60-83, never replays `test-vectors.csv`. Every case sent to the external verifier therefore keeps a 66-byte public key and a 132-byte signature, even though no other script in the repository runs `test-vectors.csv` against a compiled verifier binary.

### Why it matters

In `libsecp521r1`, `secp521r1_ec_pubkey_parse` accepts 67-byte compressed and 133-byte uncompressed or hybrid SEC1 keys and `secp521r1_schnorrsig_verify` re-encodes the parsed point into 66 bytes while reading 132 signature bytes with no length parameter. All included verifiers check lengths, so this is informational, but an external C wrapper omitting either caller length check passes `differential.py` with zero mismatches while accepting non-66-byte keys and padded signatures.
