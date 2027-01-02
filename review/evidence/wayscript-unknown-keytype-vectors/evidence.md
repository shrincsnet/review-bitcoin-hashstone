# Recorded evidence — Add test vectors for all undefined key type bits in Wayscript

Question: Should the Wayscript required test vectors cover every undefined key type bit (0x08, 0x10, 0x20, 0x80) rather than only 0x04?

## FND-378984 — Wayscript's required test vector examples name undefined key type bit 0x04 but not 0x08, 0x10, 0x20 or 0x80

- Severity: **informational** · Reviews: 4
- Full record: [FND-378984](https://shrincs.review/findings/FND-378984/)

bip-wayscript.md L128 and L136-137 make any t with bit 0x04, 0x08, 0x10, 0x20 or 0x80 unknown (cost 0). The required vectors name only 0x00, 0x04 and 0x05 as undefined key types (L306), so a t != 0 test whose mask omits 0x80 can pass every listed case yet reject a 0x80 spend the text accepts.

### What is happening

This concerns the Wayscript draft, not SHRINCS. Of the five undefined bits, line 306 names only `0x04` in its
examples; "such as" allows more values, but none of `0x08`, `0x10`, `0x20` or `0x80` is required.

### Why it matters

A definedness test requiring nonzero *t*, with a mask within `0xbc` holding `0x04` but not `0x80`, classifies `0x00`,
`0x04`, `0x05` and all defined types correctly, passing every listed case with those examples. Yet it takes `0x80` as
defined with no components; if it then applies line 170 with expected size 0, it rejects a `0x80` key with 32-byte
*key_data* and a 65-byte signature that the text accepts. Lines 407-410 give bit `0x80` a separate
purpose. Omitting `0x08`, `0x10` or `0x20` acts alike.
