# Recorded evidence — Add missing test vectors for tapscript budget, sigcache entry and P2MR annex ordering

Question: Should we add the missing test vectors and unit tests that pin down 0xc2 sigops budget accounting, Schnorr signature cache entry inputs, and one-element P2MR witness annex handling?

## FND-343274 — No published 0xc2 vector of the draft puts OP_CHECKSIGVERIFY and OP_CHECKSIGADD in one leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-343274](https://shrincs.review/findings/FND-343274/)

No row of bip-tapscript-c2/test-vectors.json, the draft's published corpus, puts OP_CHECKSIGVERIFY and OP_CHECKSIGADD in one leaf; the add is in 19 witnesses, never beside a verify. Built and run against the pinned node, which no earlier record of this gap did.

### What is happening

No row of those 200 puts OP_CHECKSIGVERIFY and OP_CHECKSIGADD in one leaf. OP_CHECKSIGADD appears in
19 of the witnesses, fifteen beside an OP_CHECKSIG and four alone. The node's copy and the branch
head hold the same opcode sets. That the twelve boundary rows hold OP_CHECKSIG or
OP_CHECKSIGVERIFY and never the add is already known, and holds here too.

### Why it matters

Not for this node, whose one handler charges before it looks at the opcode; and the inherited
Taproot tests spend such a leaf at exactly 0 and -1, at the older leaf version and its flat charge.
It matters for a reader with only these vectors: an implementation charging the add by key type
differently satisfies every row. A mandatory key over a threshold is what a compiler emits.

## FND-338450 — No unit test checks that a Schnorr signature cache entry changes with its sighash, key or signature

- Severity: **informational** · Reviews: 2
- Full record: [FND-338450](https://shrincs.review/findings/FND-338450/)

At bitcoin-hashstone/bitcoin b469e9c9, no pinned unit test calls ComputeEntrySchnorr or varies its sighash, x-only public key and signature to check the entry changes; P-521 and SHRINCS entries have such tests, so dropping any one input passes every pinned unit test.

### What is happening

This concerns unit tests, not SHRINCS itself. No pinned unit test computes a Schnorr cache entry or checks that changing one of its three inputs changes the entry. The P-521 and SHRINCS cache tests vary the message, key and signature, requiring misses (src/test/p521_tests.cpp, lines 120-159; src/test/shrincs_tests.cpp, lines 134-189), but their entry functions are not ComputeEntrySchnorr. Other pinned unit tests using the caching checker pass storing false, so no Schnorr entry is inserted.

### Why it matters

A ComputeEntrySchnorr that omits the sighash, x-only public key or signature passes every pinned unit test, while a later cache hit would accept a different input without verifying it. An implementer relying on the unit tests to pin the entry contract is not warned.

## FND-352117 — No vector makes a one-element P2MR witness begin with the 0x50 annex tag

- Severity: **informational** · Reviews: 1
- Full record: [FND-352117](https://shrincs.review/findings/FND-352117/)

Entry 118 is the only one-element witness (a 0xc5 control block); every 0x50-leading element is last in a 2-, 3- or 4-element witness. Reducing all 168 entries, the shipped order and a strip-before-count order agree everywhere, so a one-element 0x50 witness is the missing input that pins the order.

### What is happening

Entry 118 ("p2mr/short: one element") is the file's only one-element witness, and its element is a 65-byte control block beginning 0xc5. Of the eight entries whose last element begins 0x50, the four pay-to-merkle-root ones (94, 95, 96, 119) have two or three elements and the four tapscript budget rows (161-164) have four. No entry gives a one-element witness whose element begins 0x50, so no replay shows the count rule applied before the annex tag.

### Why it matters

Narrowly, yes. Judging all 168 witnesses under the shipped order and under an order that drops a trailing tagged element before the size rule gives the same outcome for every entry; the single element 0x50 is the only shape in this region where the orders disagree, giving the mismatch error as shipped and the empty-witness error under the variant. Spend decisions do not differ, so this fixes which error is reported, not a spend that could be misjudged.
