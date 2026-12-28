# Recorded evidence — Add missing SHRINCS Verify cases: width-transition indicators, final auth node, checksum extremes

Question: Should the SHRINCS unit tests and vectors exercise Verify at the leaf-index width-transition indicators, the top layer's final authentication node, and the WOTS-TW checksum extremes and chain 34?

## FND-187235 — malformed_input omits all eight leaf-index width transition indicators

- Severity: **informational** · Reviews: 3
- Full record: [FND-187235](https://shrincs.review/findings/FND-187235/)

In PR 6 shrincs_tests.cpp L117, malformed_input probes eight indicators; none of the eight width-transition values 0xde..0xf7 is probed, and no vector row uses them, so Verify is never called with them.

### What is happening

None of those eight is in the L117 set, and none is `sig[0]` in the 44
vector rows (indicators 0, 65, 185, 190, 191, 192, 251, 252, 253, 254, 255)
or in the derived bit-flip, truncation, extension and
`leaf_index_of_four_bytes` signatures. Only `signature_size` L100-103 names
them, calling `SignatureSize` directly without `Verify`. So `Verify` is
never called with any of the eight indicators, at any length.

### Why it matters

Test coverage only; the pinned verifier is correct on reading. A size or
parse error confined to those boundaries in `Verify` (its own width at
L365) would pass every test. Discriminating case: add the eight to L117,
and a signature at indicator 0xee (depth 17, 806 bytes) through `Verify`.

## FND-194034 — No test corrupts the top layer's final authentication node or three checksum chains of a stateless signature

- Severity: **informational** · Reviews: 4
- Full record: [FND-194034](https://shrincs.review/findings/FND-194034/)

The stateless byte-flip loop stops at byte 5755. Bytes 5761-5776, the top layer's final authentication node, and the checksum chains of layers 0, 1 and 4 are never corrupted at unchanged length in either hashstone pass; the stateful suite has an explicit final-byte row, the stateless suite has none.

### What is happening

This is about the hashstone test suites, not SHRINCS itself. The last flipped byte is 5755, and cutting or extending a signature fails on length first, so bytes 5761-5776 - the top layer's ninth, final authentication node - never see a bit flip at unchanged length; neither do the checksum chains of layers 0, 1 or 4. Layers 2 and 3 each get one. The data files' stateless failure rows pair a valid signature with a wrong message or context, complement the indicator, or are all-zero.

### Why it matters

No property is known to break: rejection of corrupted chains is exercised at many other positions. But the suite's goal lacks evidence here - an error reading only the top layer's final node, or recomputing only those three checksums, would pass the whole suite. The stateful case has an explicit final-byte row; the stateless counterpart does not exist.

## FND-202588 — Stateless SHRINCS tests omit WOTS-TW checksum extremes and checksum-chain-34 corruption

- Severity: **informational** · Reviews: 4
- Full record: [FND-202588](https://shrincs.review/findings/FND-202588/)

At 99618baa, the seven valid stateless vectors reach only WOTS-TW checksums 172-288 (and 151-336 across all 998 test calls), never 0 or 480; the byte-flip loop hits chain 32 at layer 3 and chain 33 at layer 2, never chain 34, while chain index 15 appears 87 times.

### What is happening

This is about the hashstone test suite, not SHRINCS itself. The seven valid stateless rows give 35 WOTS-TW instances with checksums 172-288; all 998 test calls stay in 151-336, never 0 or 480. Sampled flips touch chain 32 once (layer 3, byte 4882) and chain 33 once (layer 2, byte 4203), never chain 34. Chain index 15 occurs 87 times.

### Why it matters

No verifier defect is known; positive rows check chain 34 at their index values, including 15. An implementation that diverges only at checksum 0 or 480, such as one clamping at nibble sum zero, passes every existing test; nothing I read requires vectors for those two values beyond the checksum domain in BIP 363 lines 1403-1448. The comment requires rejecting any changed part, but no chain-34 byte is sampled. Every wrong version I can name for general chain computation is already caught by the valid rows.
