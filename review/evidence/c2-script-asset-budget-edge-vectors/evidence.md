# Recorded evidence — Add 0xc2 script vectors for unknown-key CHECKSIG in dead branches and empty signatures at zero budget

Question: Should the shared 0xc2 script assets pin that an unexecuted CHECKSIG costs nothing and that an empty signature is free for every key type, even at budget 0?

## FND-285423 — Shared 0xc2 vectors omit unknown-key OP_CHECKSIG in a false branch

- Severity: **informational** · Reviews: 0
- Full record: [FND-285423](https://shrincs.review/findings/FND-285423/)

Neither pq_script_assets.json version puts OP_CHECKSIG with an unknown public key in an unexecuted OP_IF branch of a 0xc2 leaf. A false-branch policy or validation-weight regression would pass every row.

### What is happening

This concerns hashstone test coverage, not SHRINCS itself. No asset row puts unknown-key OP_CHECKSIG in an unexecuted OP_IF branch. The only conditional 0xc2 script has no signature opcode.

### Why it matters

Evaluating that check in a false branch could trigger unknown-key policy or deduct weight while every row still passes. The interpreter correctly skips ordinary opcodes there.

## FND-290119 — Shared script vectors check an empty signature at budget 0 for P-521 keys only

- Severity: **informational** · Reviews: 0
- Full record: [FND-290119](https://shrincs.review/findings/FND-290119/)

Of 18 empty-signature checks in the 168 rows of pq_script_assets.json, one runs with a budget of exactly 0, against a P-521 key. For 48-byte SHRINCS keys the lowest is 298, for the 49-byte unknown key 299, for 32-byte keys 121. Charging those empty signatures 160, 50 and 50 changes no row's result.

### What is happening

This is about the node's shared test vectors, not SHRINCS itself. No row checks an empty signature with a budget of 0 for a 48-byte SHRINCS key, a 49-byte unknown key or a 32-byte key. Their lowest budgets at such a check are 298, 299 and 121. An implementation that wrongly charges 160 for an empty SHRINCS signature, or 50 for the other two, still gets every listed result.

### Why it matters

The node's code is right. The gap matters to other implementations that rely on this file. With the wrong 160 charge, a 1-of-6 SHRINCS threshold script with one 548-byte signature and five empty ones would be rejected, although it is valid.
