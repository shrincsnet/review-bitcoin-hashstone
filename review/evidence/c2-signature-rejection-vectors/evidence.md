# Recorded evidence — Add leaf-0xc2 signature rejection vectors for BIP340, stateless SHRINCS and depth-0 SHRINCS

Question: Should the vector corpora include negative cases for wrong BIP340 signatures, stateless SHRINCS with an explicit 0x00 hash type, and invalid depth-0 P2MR SHRINCS spends?

## FND-193121 — No leaf-0xc2 vector or functional test rejects a wrong BIP340 signature under a 32-byte key

- Severity: **informational** · Reviews: 3
- Full record: [FND-193121](https://shrincs.review/findings/FND-193121/)

bip-tapscript-c2.md step 8 makes a 32-byte key in leaf 0xc2 run BIP340 verification. In pq_script_assets.json, test-vectors.json and the functional tests every 64-byte signature under such a key is valid; the only 0xc2 failure is a size error. A 0xc2 check that skips verification passes them all.

### What is happening

The shared vector file, the BIP's vector file and the functional tests never give a 0xc2 leaf a 64-byte signature that fails BIP340 verification under a 32-byte key. Every such signature is valid. The only failing 0xc2 case on a 32-byte key uses a SHRINCS signature, which fails on size before verification. The tests with a wrong BIP340 signature all run in leaf 0xc0.

### Why it matters

A 0xc2 implementation that checks the signature size but skips or ignores the BIP340 result would accept any 64-byte signature under a 32-byte key, yet it passes every 0xc2 vector and test. Bitcoin Core is correct: the same function verifies BIP340 signatures in 0xc0 and 0xc2. The risk is for other implementations checked against these vector files, and as a guard if the node's 0xc2 path ever stops sharing that function.

## FND-192331 — Script vectors omit stateless SHRINCS explicit 0x00 hash type failure case

- Severity: **informational** · Reviews: 4
- Full record: [FND-192331](https://shrincs.review/findings/FND-192331/)

Both bip-tapscript-c2/test-vectors.json and pq_script_assets.json cover explicit trailing 0x00 for P-521 (133B) and stateful SHRINCS (597B, ind=0xfb) with exact hash-type errors, but omit stateless SHRINCS (5,778B, ind=0xff).

### What is happening

The shared script vector files test this rule for P-521 and for one stateful SHRINCS signature, but they omit any stateless SHRINCS signature of 5,778 bytes ending in 0x00. Scanning all 200 entries of bip-tapscript-c2/test-vectors.json and all 168 entries of src/test/data/pq_script_assets.json finds zero stateless explicit-zero vectors.

### Why it matters

The missing case is low impact because CheckShrincsSignature checks the trailing byte identically for both stateful and stateless indicator values. Still, a port that branches separately on the stateless indicator could silently accept a 5,778-byte signature ending in 0x00 while passing every published vector.

## FND-198823 — No depth-0 P2MR 0xc2 SHRINCS spend vector covers valid and invalid-signature cases

- Severity: **informational** · Reviews: 3
- Full record: [FND-198823](https://shrincs.review/findings/FND-198823/)

pq_script_assets.json's two depth-0 P2MR 0xc2 rows (109, 110) are P-521 successes; its SHRINCS rows (100-102) are depth 1 with 33-byte control blocks. The BIP 360 vectors have only depth-0 0xc0 CHECKSIG cases, so no depth-0 SHRINCS spend or invalid-signature rejection is pinned in either corpus.

### What is happening

This concerns test data, not SHRINCS. In src/test/data/pq_script_assets.json, the only P2MR rows with a 1-byte 0xc3 control block are rows 109 and 110 (lines 3274 to 3316); both are P-521 leaves expecting success. SHRINCS rows 100 to 102 (lines 3080 to 3142), including the invalid-signature row, use a 33-byte control block at depth 1. The BIP 360 vectors contain no 0xc2 leaf: their only depth-0 spends are 0xc0 CHECKSIG rows with control block c1, one success and one missing-signature failure (p2mr_spending.json, lines 163 to 187 and 1598 to 1609).

### Why it matters

An implementation that skips SHRINCS checks or mishandles 0xc2 only at depth 0 passes every pinned case. The depth-0 0xc2 rows pin control-block size, masking and P-521 execution, but no valid SHRINCS spend or invalid-signature rejection at depth 0.
