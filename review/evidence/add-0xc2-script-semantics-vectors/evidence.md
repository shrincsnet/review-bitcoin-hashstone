# Recorded evidence — Add 0xc2 vectors for false final items, annex hashing, NUMEQUAL and empty-key CHECKSIGADD

Question: Should the shared 0xc2 vectors pin false-item sizes, annex payload hashing, numeric equality encodings, empty-key CHECKSIGADD and the mixed-key CHECKSIGADD leaf?

## FND-366625 — Shared 0xc2 vectors omit nonempty false final items up to 520 bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-366625](https://shrincs.review/findings/FND-366625/)

In the two shared spend files, every 0xc2 result rejected for being false is empty or 6,000 bytes long. Neither file checks a one-byte 0x80 or a 520-byte negative zero. Hashstone tests both in its own truth_values test.

### What is happening

This is a gap in Hashstone's shared script tests, separate from SHRINCS signature verification. When a 0xc2 spend fails because its last item is false, the node file only tests empty items. The draft file also tests two 6,000-byte items. Neither tests a nonempty false result of 520 bytes or less.

### Why it matters

Hashstone stores the truth value only above 520 bytes. An implementation that treats every nonempty result as true when reading shorter items directly could pass both files. Hashstone's own C++ tests catch this mistake.

## FND-369184 — No signed annex vector carries a nonzero annex payload byte

- Severity: **informational** · Reviews: 2
- Full record: [FND-369184](https://shrincs.review/findings/FND-369184/)

Answer to ASK-042310: only one of the eight annexes in the shared vectors has a nonzero payload byte (50 01), and that future-leaf row checks no signature; all six signature-bearing annex rows use the marker alone or marker plus zero bytes, so a marker-and-length annex hash passes every signed row.

### What is happening

This finding is about the hashstone Bitcoin tree, not about SHRINCS itself. Seven of the eight annexes are the marker alone or the marker followed only by zero bytes. The eighth is the marker plus a single 0x01 byte, in a row whose leaf version is unknown to the checker, so it succeeds without any signature being checked. Every annex row carrying a checked signature therefore has only zero payload bytes.

### Why it matters

An implementation that hashed only the marker and length of an annex would produce the same signature hash as the reference code for every signed row in this set, so the set would pass it unchanged. The one property these vectors could pin down, that payload bytes enter the signature hash, is exercised by no signed row; the paired signed rows distinguish only whether an annex is present, never what it contains.

## FND-369673 — No 0xc2 vector runs OP_NUMEQUAL on two encodings of one number, so numeric equality is unpinned

- Severity: **informational** · Reviews: 3
- Full record: [FND-369673](https://shrincs.review/findings/FND-369673/)

In the 168-row shared script vector file, OP_NUMEQUAL runs in 7 leaves of version 0xc2 (rows 29, 43-45, 103, 109, 110), always as a count check against a literal after OP_CHECKSIGADD. No row feeds it two byte strings that differ only in encoding length, such as 01 and 0100.

### What is happening

This concerns the Hashstone Bitcoin fork, not the SHRINCS scheme itself. The file runs OP_NUMEQUAL in seven 0xc2 leaves, but only as a final count check after OP_CHECKSIGADD, against a literal 1 or 2. No row compares two encodings of one number, such as 01 and 0100, so the file does not show whether equality ignores encoding length.

### Why it matters

An implementation could compare the raw bytes instead of the numbers and still pass every row. The two behaviours then differ only on padded inputs, which the file never supplies. Since the file is meant as a conformance set, that difference would go unnoticed.

## FND-369686 — The shared script vectors never run an empty public key through OP_CHECKSIGADD

- Severity: **informational** · Reviews: 2
- Full record: [FND-369686](https://shrincs.review/findings/FND-369686/)

pq_script_assets.json has two empty-public-key rows, both using OP_CHECKSIG. No row combines an empty key with OP_CHECKSIGADD, so the add form of the empty-key rule is unchecked by the shared vectors and by the Python test that generates them.

### What is happening

This concerns the bitcoin-hashstone test vectors, not the SHRINCS text itself. No row in the file runs an empty public key through OP_CHECKSIGADD. The question asked whether such a row exists; it does not. The empty-signature and empty-key rules differ, and the add form is the only place the two sit next to each other.

### Why it matters

It is informational. In interpreter.cpp (lines 396 to 399) the empty-key error is raised after the signature check, and OP_CHECKSIGADD calls the same helper, so the code appears to behave as expected. A second implementation checked against these vectors could still treat the empty key as adding zero when the signature is empty, and nothing would flag it.

## FND-371160 — P2TR 0xc2 vectors omit a two-key secp256k1-SHRINCS OP_CHECKSIGADD leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-371160](https://shrincs.review/findings/FND-371160/)

pq_script_assets.json row 46 is a P2TR 0xc2 hybrid using CHECKSIGVERIFY+CHECKSIG; P2MR row 103 is the only 32B secp256k1+48B SHRINCS CHECKSIGADD leaf. Taproot 2-of-2 threshold hybrid mixed-key behavior is untested.

### What is happening

In `pq_script_assets.json`, P2TR row 46 (`c2/hybrid`) is the sequential `PUSH32 OP_CHECKSIGVERIFY PUSH48 OP_CHECKSIG` leaf. P2MR row 103 (`p2mr/shrincs2`) is the only leaf combining a 32-byte secp256k1 key and a 48-byte SHRINCS key under `OP_CHECKSIGADD`. P2TR rows 43-45 (`c2/add2`) use two 48-byte SHRINCS keys. No P2TR 0xc2 row combines the two key sizes under `OP_CHECKSIGADD`.

### Why it matters

Both output types share `EvalChecksigTapscript`, so this is a vector gap, not a consensus bug. However, P2TR mixed keys are tested only with `OP_CHECKSIGVERIFY`/`OP_CHECKSIG`, while mixed-key `OP_CHECKSIGADD` is tested only on P2MR. A P2TR-specific regression in mixed-key `OP_CHECKSIGADD` passes all 168 rows and functional tests.
