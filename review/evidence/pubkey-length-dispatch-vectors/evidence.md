# Recorded evidence — Extend pubkey-length dispatch vectors and add a 0xc0 weight-versus-discourage relay test

Question: Should the shared tapscript-c2 vectors and relay tests cover keys of 31, 47, 65, 67 and 133 bytes, P2MR rows with 48/66-byte keys, and the exact weight boundary for unknown key types?

## FND-190764 — Shared tapscript-c2 vectors omit 31-, 47-, and 65-byte pubkeys beside the 32/48/66 thresholds

- Severity: **informational** · Reviews: 3
- Full record: [FND-190764](https://shrincs.review/findings/FND-190764/)

Both shared vector files cover every dispatch branch, including 0-byte keys, but neither contains a 31-, 47-, or 65-byte key; pq_script_assets.json also lacks the 67- and 133-byte rows test-vectors.json has.

### What is happening

This concerns the two shared vector files, which are meant to pin that dispatch. pq_script_assets.json and bip-tapscript-c2/test-vectors.json both exercise 0-, 32-, 33-, 48-, 49-, and 66-byte public keys at signature checks; test-vectors.json also has 67- and 133-byte keys, while pq_script_assets.json has neither. Neither file ever checks a 31-, 47-, or 65-byte key, the lower neighbour of each threshold. A verifier that treated 31 bytes as BIP340, 47 as SHRINCS, or 65 as P-521 would pass every row in both files.

### Why it matters

An off-by-one length test in a leaf-version-0xc2 verifier can pass both suites while giving the wrong type, charge, and acceptance behaviour for those three lengths. pq_script_assets.json also cannot catch a 67-byte key misread as P-521, because the 67- and 133-byte rows exist only in test-vectors.json.

## FND-187553 — pq_script_assets.json has no P2MR row testing a 0xc0 leaf with a 48- or 66-byte key

- Severity: **informational** · Reviews: 3
- Full record: [FND-187553](https://shrincs.review/findings/FND-187553/)

In pq_script_assets.json, rows 78 and 139 test 48- and 66-byte keys in a 0xc0 leaf with a one-byte signature, but both spend witness v1 P2TR outputs. All 17 P2MR rows with a 0xc0 leaf push only 32-byte keys, so no P2MR row exercises the unknown-key path for either length.

### What is happening

This finding is about the hashstone Bitcoin test data, not SHRINCS itself. In src/test/data/pq_script_assets.json, rows 78 and 139 put a 48-byte and a 66-byte key in a leaf version 0xc0 script and spend with the one-byte signature 0x01, but both spent outputs are witness v1 P2TR outputs, not witness v2 P2MR outputs. Among the 32 P2MR rows that carry a control block, all 17 leaf version 0xc0 scripts push only 32-byte keys. No P2MR row places a 48-byte or 66-byte key in a leaf version 0xc0 script.

### Why it matters

An implementation that routed 48-byte or 66-byte keys to SHRINCS or P-521 only along the P2MR path, or only for witness v2 outputs, would pass every row. The shipped interpreter is correct; the gap is in what the fixed vectors test.

## FND-193687 — No relay test pins 0xc0 48/66-byte key weight versus discourage order

- Severity: **informational** · Reviews: 3
- Full record: [FND-193687](https://shrincs.review/findings/FND-193687/)

No functional test pins the 50-weight versus discourage order at relay for a 48- or 66-byte key in 0xc0: the 48-byte relay case has 330 weight, the 66-byte case is block-only with 284, and neither uses 50 or 49 left. Standard witnesses can reach both: 50 returns discourage, 49 weight.

### What is happening

The tests do not pin this order at relay for a 48- or 66-byte key in 0xc0. The existing 48-byte relay assertion has 330 weight and leaves 280 after the charge; the 66-byte case is block-only with 284 weight; no test uses 50 or 49 weight left. Both boundaries are reachable in a standard witness with five prior 32-byte checks and padding: 50 left returns the discourage error, 49 left returns the weight error.

### Why it matters

An implementation that tested the discourage flag before debiting 50 weight, or skipped the debit for unknown key types, would report the wrong relay reject reason at the boundary while all existing tests still pass.
