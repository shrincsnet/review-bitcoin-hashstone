# Recorded evidence — Add 0xc2 sigops-budget boundary vectors for 50-unit and 750-unit charges

Question: Should the 0xc2 vectors test exact-budget pass and fail pairs for the 50-unit charge and for 750 charged by key size rather than by signature byte?

## FND-191011 — Exact 0/-1 budget rows omit the 50-unit charge and 32-byte-key boundary

- Severity: **informational** · Reviews: 3
- Full record: [FND-191011](https://shrincs.review/findings/FND-191011/)

Both 0xc2 vector files have exact 0/-1 sigops budget pairs only for 160, 750 and 201; no row ends on a 50-unit charge and no 32-byte-key row approaches the boundary (tightest leaves 105). pq_script_assets.json has 168 entries, not 200.

### What is happening

Neither vector file exercises an exact 0 or -1 budget boundary whose last charge is 50. All nine exact-budget rows end on 160, 750 or 201: 1610/1609 and 6650/6649 combine 29 or 118 fifty-unit unknown-key checks with a final SHRINCS charge, and 603/602, 603/603 and 603/602 use only 201 charges. The 21 rows in the node file and 12 in the draft file containing a 32-byte secp256k1 key check never hit a weight error; the tightest leaves 105 units.

### Why it matters

The reference node matches the text, but an independent verifier that charges 0 for 32-byte keys, or accepts or rejects at a 50-unit boundary, still passes every vector and test replay, so the corpora do not pin that specified charge.

## FND-192321 — No 0xc2 vector or test gives a 32-byte or unknown-size key a 0xff-led signature, so 750 keyed on sig[0] passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-192321](https://shrincs.review/findings/FND-192321/)

bip-tapscript-c2 charges 750 only when pk is 48 bytes and sig[0] = 255; other sizes pay 50. No stored 0xc2 vector or deterministic test gives a non-48-byte key a 0xff-led signature, so a verifier keying 750 on sig[0] alone passes them all.

### What is happening

No entry of the two vector files, and no deterministic unit or functional test, gives a 32-byte or unknown-size key in a 0xc2 leaf a non-empty signature whose first byte is 255. Every signature starting with 255 is either a SHRINCS signature or a short one under a 48-byte key. A verifier that charges 750 whenever the first byte is 255, as the rationale's "taken up front" (lines 381-382) could suggest, passes every stored vector and every deterministic test; the random-key functional spends catch it only about 1 in 256 runs.

### Why it matters

The node matches the text. A verifier with that shortcut would reject about 1 in 256 valid single-key BIP340 spends in 0xc2 leaves with a weight error, and nothing in the shared vectors shows it.
