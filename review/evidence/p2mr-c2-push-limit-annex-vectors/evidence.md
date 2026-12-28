# Recorded evidence — Add P2MR leaf 0xc2 push-limit and annex vectors

Question: Should the P2MR leaf-version 0xc2 paths have vectors for the 6,000/6,001-byte script-push limit and for annex handling?

## FND-187298 — pq_script_assets.json annex vectors omit P2MR leaf 0xc2, 1-item 0x50 and >520B cases

- Severity: **informational** · Reviews: 3
- Full record: [FND-187298](https://shrincs.review/findings/FND-187298/)

All 168 entries classified: leaf-0xc2 annexes only on P2TR (161-164, P-521 key, 40-41 B; 165 absent annex), none on P2MR (100-110 annex-free), no 1-item 0x50 witness, no annex over 41 B, and no P2TR key-path entry.

### What is happening

The 168-entry vector file has leaf-version 0xc2 annex rows only for Taproot outputs: entries 161-164 use a P-521 key and 40- or 41-byte annexes; entry 165 omits the annex. All 11 P2MR leaf-version 0xc2 entries (100-110) have no annex; P2MR annex rows cover only leaf versions 0xc0 and 0xc4 (94-96) and the two-element failure (119). No entry has a one-item witness starting 0x50 or an annex longer than 41 bytes.

### Why it matters

The annex is excluded from the initial stack and from the 520-byte and 6,000-byte element limits, and a lone 0x50 item is not an annex. An implementation that caps annex size, strips a lone 0x50 item, or mishandles an annex on a P2MR leaf-version 0xc2 spend passes every vector while disagreeing on edge-case validity. The node is correct; coverage is untested.

## FND-187440 — P2MR-output 0xc2 leaf rows in both vector files never test the 6,000/6,001-byte push boundary

- Severity: **informational** · Reviews: 3
- Full record: [FND-187440](https://shrincs.review/findings/FND-187440/)

Both corpora re-check the raised element limit on P2MR 0xc2 leaves, but every push-limit row spends a P2TR output: no p2mr/ row in either file pushes over 67 bytes, and the 5,778-byte signature element exists only in P2TR form, so push-limit enforcement on the P2MR path is untested in both files.

### What is happening

This is not about SHRINCS itself; it is about its two test-vector files. In both, every row near the raised push limit spends a P2TR output: a 6,000-byte push accepted, a 6,001-byte push rejected, a 6,000-byte OP_PUSHDATA4 accepted. The 52 rows labeled `p2mr/` check the element side exactly - 6,000 bytes accepted, 6,001 rejected, a 5,777-byte signature accepted - but their largest script push is 67 bytes, and the 5,778-byte element exists only in P2TR-form rows.

### Why it matters

Line 96 extends the 6,000-byte limits to the new P2MR path, yet the corpora re-check only the element side there. A port capping pushes at 520 bytes, or not at all, only there passes every row; the replay harness adds no further case.

## FND-279515 — No P2MR row in pq_script_assets.json tests a script push at the 6,000-byte limit of leaf version 0xc2

- Severity: **informational** · Reviews: 2
- Full record: [FND-279515](https://shrincs.review/findings/FND-279515/)

All 11 P2MR leaf version 0xc2 rows in the 168-row file push at most 66 bytes from the script; the 6,000/6,001-byte pair is a witness element only. Only Taproot rows test the push limit, so an old 520-byte push limit kept for P2MR leaves alone passes the whole file.

### What is happening

This is about the shared test file, not the SHRINCS signature scheme or the interpreter. Its eleven P2MR rows with leaf version 0xc2 (lines 3080-3317) never test the push limit. The two c2_drop rows supply 6,000 and 6,001 bytes as a witness element, and their script is OP_DROP OP_1, with no push. The largest push in any of the eleven scripts is a 66-byte P-521 key. None uses OP_PUSHDATA2 or OP_PUSHDATA4.

### Why it matters

The cited interpreter is correct: P2MR and Taproot leaves share both checks. But another implementation that kept the older 520-byte push limit for P2MR leaves only would agree with every row in the file and still reject a valid spend. If it made that mistake for Taproot as well, the Taproot rows would show it.
