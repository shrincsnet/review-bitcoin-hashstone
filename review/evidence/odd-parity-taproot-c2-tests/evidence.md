# Recorded evidence — Test Taproot leaf 0xc2 spends under odd output-key parity deterministically

Question: Should the Taproot 0xc2 tests always include a spend with control byte 0xc3 (odd output key) rather than relying on a random internal key?

## FND-243267 — No node test spends a Taproot 0xc2 leaf under an odd-parity output key on every run

- Severity: **informational** · Reviews: 4
- Full record: [FND-243267](https://shrincs.review/findings/FND-243267/)

feature_tapscript_c2.py and feature_p521_tapscript.py each build one Taproot output from a random internal key, and all 132 P2TR rows in pq_script_assets.json have control bit 0 clear. No PR 7 test deterministically spends a Taproot 0xc2 leaf with control byte 0xc3.

### What is happening

This concerns the Bitcoin Core hashstone-rest branch tests, not SHRINCS itself. No test in that branch deterministically spends a Taproot 0xc2 leaf under an odd output key (control byte 0xc3) on every run. Both feature_tapscript_c2.py (line 326) and feature_p521_tapscript.py (line 111) build one Taproot output from a random internal key, setting control bit 0 from negflag (lines 183-185 and 204-206). All 132 P2TR entries in src/test/data/pq_script_assets.json have control bit 0 clear, and feature_taproot.py skips 0xc2 (lines 1158-1161).

### Why it matters

The node's consensus and relay code masks control[0] properly today, so nothing fails now. However, roughly one in four full runs tests zero odd-parity Taproot 0xc2 spends, and the unit asset test never runs one. A change breaking bit-0 masking for 0xc2 in consensus dispatch or standard-witness relay checks could pass unit tests and slip past CI.
