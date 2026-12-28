# Recorded evidence — Add 0xc2 OP_CHECKSIGADD vectors for wrong signatures and 6,000-byte inline keys

Question: Should the 0xc2 vectors cover OP_CHECKSIGADD with a wrong non-empty signature in an unneeded slot and with 6,000-byte inline unknown keys?

## FND-189518 — No c2 or p2mr vector puts a wrong non-empty signature in an unneeded OP_CHECKSIGADD slot

- Severity: **informational** · Reviews: 3
- Full record: [FND-189518](https://shrincs.review/findings/FND-189518/)

bip-tapscript-c2.md makes OP_CHECKSIGADD fail the script on any wrong non-empty signature. No c2 or p2mr vector tests this in an unneeded threshold slot, so adding 0 keeps every verdict across all three key types; P-521 and 0xc2 secp256k1 keys have no failing non-empty OP_CHECKSIGADD test at all.

### What is happening

This is about the tapscript leaf version 0xc2 and P2MR test vectors, not the SHRINCS signature algorithm itself. No entry in bip-tapscript-c2/test-vectors.json, src/test/data/pq_script_assets.json, or p2mr_spending.json puts a wrong non-empty signature in an unneeded OP_CHECKSIGADD threshold slot. The only failing non-empty OP_CHECKSIGADD entries are 2-of-2 scripts (entry 45 for SHRINCS; row 99 in pq_script_assets.json for a 0xc0 secp256k1 key) that still fail if OP_CHECKSIGADD adds 0. No vector or functional test tries a failing non-empty OP_CHECKSIGADD signature for a 66-byte P-521 key or a 0xc2 32-byte key.

### Why it matters

A verifier whose OP_CHECKSIG conforms but whose OP_CHECKSIGADD adds 0 on failed non-empty signatures matches every verdict across all three vector files (assuming test-vectors.json entry 193's recorded error reflects three valid signatures), and passes Bitcoin Core's error-string checks for P-521 and 0xc2 32-byte keys, while accepting invalid 2-of-3 spends.

## FND-190634 — 0xc2 vectors omit 6,000-byte inline unknown keys in OP_CHECKSIGADD with empty and full-size signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-190634](https://shrincs.review/findings/FND-190634/)

No deterministic vector feeds OP_CHECKSIGADD a 6,000-byte inline unknown key with an empty signature or a 6,000-byte inline signature. The existing direct unknown-key ADD uses 49-byte keys; three BIP and two shared big-push scripts use no ADD.

### What is happening

This concerns the node's tests, not SHRINCS itself. feature_tapscript_c2.py, lines 278 and 389, has one direct unknown-key OP_CHECKSIGADD: a 49-byte key and a 600-byte signature. My census of all 200 BIP and 168 shared JSON vectors found no 6,000-byte inline unknown key in any OP_CHECKSIGADD, with either an empty signature or a 6,000-byte non-empty inline signature. The big-push scripts use no ADD.

### Why it matters

The implementation matches the rule, but no deterministic vector proves that maximal inline items reach the unknown-key branch, leave n unchanged for an empty signature, increment n otherwise, debit exactly 50, and encounter relay discouragement. A later change at this boundary could pass all the existing vectors.
