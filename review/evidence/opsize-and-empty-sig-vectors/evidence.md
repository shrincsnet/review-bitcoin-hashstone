# Recorded evidence — Add OP_SIZE sign-pad vectors and empty-signature 0xc0 vectors for 48- and 66-byte keys

Question: Should pq_script_assets.json cover OP_SIZE on items of 0, 128, 520, and 521 bytes, and empty signatures for 48- and 66-byte keys in leaf 0xc0?

## FND-342572 — pq_script_assets OP_SIZE covers only 600 and 6,000 bytes; the 128..255-byte sign pad is untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-342572](https://shrincs.review/findings/FND-342572/)

Executed census: OP_SIZE runs twice in pq_script_assets.json, on 600- and 6,000-byte items, both memoized. A one-line mutant that drops CScriptNum's 0x00 to 0x80 sign pad passes all 159 executable rows unchanged; no test in the tree runs OP_SIZE on an item of 128..255 bytes.

### What is happening

This is about the shared script asset file, not SHRINCS. Across its 168 spends OP_SIZE runs in exactly two, on a 600-byte item and a 6,000-byte item. Both are above the 520-byte element size, so neither shows the opcode on a smaller item, and neither length needs the extra zero byte. Nothing in the file runs OP_SIZE on an item of 128 to 255 bytes, the one range where that byte changes the result.

### Why it matters

An implementation that leaves the zero byte out satisfies all 168 shared spends and differs from the reference only on a leaf that checks a length in that range. The reference is correct; the coverage is missing.

## FND-342937 — pq_script_assets.json has no empty-signature vector for a 48- or 66-byte key in leaf version 0xc0

- Severity: **informational** · Reviews: 2
- Full record: [FND-342937](https://shrincs.review/findings/FND-342937/)

In src/test/data/pq_script_assets.json, the only leaf version 0xc0 rows with a 48-byte or 66-byte key (rows 78 and 139) spend with a one-byte 0x01 signature and are P2TR outputs. No row pairs either key length in leaf version 0xc0 with an empty signature to confirm the check leaves false.

### What is happening

This finding is about the hashstone Bitcoin test data, not SHRINCS itself. In src/test/data/pq_script_assets.json, rows 78 and 139 place a 48-byte and a 66-byte key in a leaf version 0xc0 script and spend with a one-byte 0x01 signature; both spend P2TR outputs. No row in the file pairs either key length in leaf version 0xc0 with an empty signature; the only empty-signature leaf version 0xc0 rows use 32-byte keys.

### Why it matters

An implementation that made an unknown key type succeed even with an empty signature, or that mishandled the empty-signature result for these key lengths in leaf version 0xc0, would pass every current row. The interpreter is correct, but the negative case is not pinned by these shared vectors.
