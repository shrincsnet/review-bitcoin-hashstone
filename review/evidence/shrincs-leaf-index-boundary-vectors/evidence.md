# Recorded evidence — Add SHRINCS leaf-index boundary and Merkle-climb vectors across all depths

Question: Should the SHRINCS vector set pin max-valid index, out-of-range index, and right-child climbing at every leaf depth, so that each of those checks is rejected or accepted by exactly one rule?

## FND-194406 — SHRINCS tests omit max-valid and unused-high-bit leaf index cases at 26 partial-byte depths

- Severity: **informational** · Reviews: 3
- Full record: [FND-194406](https://shrincs.review/findings/FND-194406/)

Across the shared, script-level and functional SHRINCS verification tests, 28 leaf depths have a non-byte index width; only depths 1 and 3 accept the maximum index and contain a set unused high bit, leaving 26 depths with neither boundary.

### What is happening

shrincs_vectors.json, pq_script_assets.json and bip-tapscript-c2/test-vectors.json, with functional-test signatures, cover the boundaries only at depths 1 and 3. Maximum-index acceptance occurs only at depth 1 (index 1) and depth 3 (index 7); a high unused bit occurs only at depth 1, via shrincs_tests\.cpp lines 45-49, and depth 3, via row 37 (index 10). The other 26 depths have neither; accepted script vectors at depths 5, 9-15, 21, 23 and 25 all use index 1, and functional tests use unbalanced trees with index 0 or 1.

### Why it matters

A verifier that rejected the maximum index, or accepted an unused high bit, at an untested depth would pass every current test. This is a test-coverage gap; the checked verifiers implement the rule correctly.

## FND-193444 — PR 6 row 37 fails WOTS+C sum-240 without shrincs.cpp line 370, leaving the range check unisolated

- Severity: **informational** · Reviews: 3
- Full record: [FND-193444](https://shrincs.review/findings/FND-193444/)

Prior checks noted missing out-of-range vectors at widths 2-4 and depth 32, assuming row 37 tests width 1. Static replay shows row 37 (depth 3, index 10) and all 8 depth-1 flips still fail WOTS+C sum-240 without shrincs.cpp line 370, leaving the range check unisolated even at width 1.

### What is happening

This is about the tests and vectors of `bitcoin-hashstone/bitcoin` pull request 6, not SHRINCS itself. The sole out-of-range vector (`shrincs_vectors.json` row 37, depth 3, index 10) edits one byte of valid row 36 and still fails `wots_c_pubkey_from_sig` with digit sum 235 instead of 240 when line 370 is deleted. All eight depth-1 index flips in `reference_vectors` likewise fail sum 240. No inspected test in `shrincs_tests.cpp`, `shrincs_vectors.json`, or `pq_script_assets.json` isolates line 370 even at one-byte width.

### Why it matters

Line 370 is correct today, and dropping it does not make a valid signature under an honest key malleable, since `leaf_index` enters `H_msg_sf` and shifts the final Merkle parent to index `leaf_index >> leaf_depth`. However, a crafted key whose `sf_root` matches that shifted climb is rejected at line 370 yet accepted without it, causing consensus disagreement undetected by tests.

## FND-196518 — Vector gap: no valid stateful vector makes the FXMSS path climb take a right child at any level 3 to 31

- Severity: **informational** · Reviews: 3
- Full record: [FND-196518](https://shrincs.review/findings/FND-196518/)

fxmss_pubkey_from_sig (shrincs.cpp L325-329 at 99618baa) takes each level's side from bit level of leaf_index. All valid stateful vectors have index <=7, so a climb that always treats the node as left child from level 3 up passes every one; one depth-32 row with index 0xFFFFFFF8 covers levels 3-31.

### What is happening

Pinned vectors never set a side bit above bit 2. The 24 valid stateful rows of
`shrincs_vectors.json` decode to indexes 0, 1, 2, 5 and 7. The 11 stateful
success signatures of `pq_script_assets.json`, and the 20 of
`bip-tapscript-c2/test-vectors.json` (bips 621d3bb8, not pinned here), all
decode to index 1. A climb that always takes the left child from level 3 up
therefore passes every valid shared and script-level vector, while rejecting
valid signatures whose leaf turns right at level 3 or higher.

### Why it matters

Nothing fails today; the climb is correct. A later change that fixed the side
to left at level 3 or above would not be noticed by any pinned vector, and
valid signatures from such leaves would be rejected.
