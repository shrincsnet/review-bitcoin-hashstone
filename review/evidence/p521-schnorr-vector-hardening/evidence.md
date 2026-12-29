# Recorded evidence — Add P-521 Schnorr vectors that catch missing pk/R validation

Question: Should the P-521 Schnorr test vectors include rows that fail only when the verifier skips the all-zero pk check or the reserved-bit (0x7e) check?

## FND-300085 — P-521 Schnorr vectors pass a verifier decoding all-zero pk as infinity

- Severity: **informational** · Reviews: 3
- Full record: [FND-300085](https://shrincs.review/findings/FND-300085/)

Row 17 of bip-p521-schnorr/test-vectors.csv (and its node JSON copy) pairs pk = 0x00*66 with another key's signature where s*G != R, so an L108 R' = s*G - e*P verifier misdecoding 0x00*66 as infinity passes all 23 CSV and 19 JSON rows while accepting (r = encode_point(k*G), s = k) forgeries.

### What is happening

This is a test-vector coverage gap, not a defect in the reference or vendored C verifiers. Row 18 crafts `r = 0x00*66` with `s = e*d`, catching verifiers that decode `r = 0x00*66` as infinity. However, row 17 pairs `pk = 0x00*66` only with another key's signature where `s*G != R`; the node JSON copies rows 0–18, the Tapscript JSON pairs `pk = 0x00*66` with empty or another key's signature, and the differential script mutates one field at a time. A verifier using `R' = s*G - e*P` that misdecodes `pk = 0x00*66` as infinity passes all 23 CSV, 19 JSON, and Tapscript rows while accepting `(r = encode_point(k*G), s = k)` forgeries for any message.

### Why it matters

Pinned implementations are unaffected, but independent implementations tested only against the published vectors would miss an all-zero-key-as-infinity defect that makes `pk = 0x00*66` anyone-can-sign.

## FND-318587 — P-521 Schnorr reserved-bit vectors fail by challenge mismatch, so verifiers with no 0x7e check pass

- Severity: **informational** · Reviews: 2
- Full record: [FND-318587](https://shrincs.review/findings/FND-318587/)

Rows 6 (pk[0]|0x02) and 11 (R[0]|0x40) of bip-p521-schnorr/test-vectors.csv keep row 1's stale s, so both fail the curve equation via the altered challenge. A verifier omitting enc[0] & 0x7e == 0 passes all 23 CSV and 19 node JSON rows yet accepts 63 freshly signed non-canonical pk and r aliases.

### What is happening

This concerns the P-521 Schnorr specification's test vectors, not the SHRINCS scheme. Rows 6 (`pk[0] | 0x02`) and 11 (`sig[0] | 0x40`) of `test-vectors.csv` (`gen_vectors.py`, lines 60 and 65) mutate valid row 1 without recomputing `e` or `s`. A verifier that omits `enc[0] & 0x7e == 0`, masks `enc[0] & 1`, and hashes raw `r` and `pk` still rejects both rows because the altered bytes change `e`, failing `s·G = R + e·P`. It passes all 23 CSV rows, all 19 JSON rows, and `differential.py`, yet accepts all 63 freshly signed non-canonical `pk` and `r` encodings.

### Why it matters

Both `reference.py` and the C library enforce `enc[0] & 0x7e == 0`. Still, an independent verifier omitting that check passes every published vector yet accepts 63 non-canonical representations per key or nonce when freshly signed, causing consensus splits.
