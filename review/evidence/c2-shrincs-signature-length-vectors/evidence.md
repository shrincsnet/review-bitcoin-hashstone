# Recorded evidence — Add 0xc2 vectors for SHRINCS signature length and index-width boundaries

Question: Should the 0xc2 vectors include stateless SHRINCS wrong-length rejections and a depth-17 stateful row?

## FND-189972 — bip-tapscript-c2 test vectors omit stateless SHRINCS S-1, S+2, and all post-budget rejections

- Severity: **informational** · Reviews: 3
- Full record: [FND-189972](https://shrincs.review/findings/FND-189972/)

In bip-tapscript-c2/test-vectors.json (200 entries), all six sig[0] = 255 stateless SHRINCS cases are valid spends (5,777B/5,778B) or step-3 sigops-budget failures. Zero entries reject S-1 (5,776B), S+2 (5,779B), explicit 0x00 hash_type, or any stateless signature past step 3.

### What is happening

This is a test-vector coverage gap in bip-tapscript-c2/test-vectors.json, not a flaw in SHRINCS itself. Only six of the 200 entries use sig[0] = 255: four valid spends (three at 5,777 bytes, one at 5,778 bytes with SIGHASH_ALL) and two sigops-budget failures (100 bytes and 5,777 bytes). Zero entries reject 5,776 bytes (S - 1), 5,779 bytes (S + 2), 5,778 bytes with hash_type 0x00, or any stateless signature past step 3.

### Why it matters

In bip-tapscript-c2/test-vectors.json (and the reference node's matching 168-entry script-asset vectors), an independent implementation that branches on sig[0] = 255 and skips stateless length, hash_type, or verification checks after charging 750 matches every verdict and error string. Core unit tests still check bare SHRINCS verification separately.

## FND-186324 — c2 vectors have no leaf depth 17 to 20, leaving the 2- to 3-byte index width change unpinned

- Severity: **informational** · Reviews: 3
- Full record: [FND-186324](https://shrincs.review/findings/FND-186324/)

The c2 entries place stateful signatures at leaf depths 1-5, 6-16, 21, 23-25, 32, 33 and 255 only. No entry has depth 17-20, so a SignatureSize that kept a 2-byte leaf index through depth 20 and used 3 bytes from depth 21 passes all 200 entries.

### What is happening

The 200 entries of `bip-tapscript-c2/test-vectors.json` hold stateful signatures at leaf depths 1-16, 21, 23, 24, 25, 32, 33 and 255 only; no entry has depth 17, 18, 19 or 20. The 8/9 change is pinned by rows 14 and 15 (660 and 677 bytes), the 24/25 change by rows 186 and 187 (918 and 935 bytes), and the four-byte width by rows 188, 189, 9 and 10. The 2-to-3-byte change has its two-byte side only (row 46, depth 16, 789 bytes); the first three-byte row is depth 21 (row 8, 870 bytes). A `SignatureSize` that used two index bytes through depth 20 passes every entry; a depth-17 row (806 bytes, indicator 0xee) would distinguish it.

### Why it matters

Informational: every recorded size matches the pinned function, and `CheckShrincsSignature` (interpreter.cpp L1913-1914) relies on it for the exact-length check, so a one-depth error at 16/17 would pass the whole suite.
