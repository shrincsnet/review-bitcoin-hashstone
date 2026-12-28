# Recorded evidence — Add SHRINCS length, parameter-bound and mixed-charge vectors

Question: Should the shared vectors pin SHRINCS size rejections, index/sum/counter bounds and mixed stateful/stateless charging?

## FND-195500 — 0xc2 test vectors omit stateful indicators at the 5,777- and 5,778-byte lengths

- Severity: **informational** · Reviews: 3
- Full record: [FND-195500](https://shrincs.review/findings/FND-195500/)

In 0xc2 test vectors, every 5,777- or 5,778-byte signature under a 48-byte key has first byte 255; no row tests another first byte above 4,616 bytes, so the 160 charge and SHRINCS size error at that length are unpinned.

### What is happening

This is a test-vector coverage gap, not a flaw in SHRINCS itself. bip-tapscript-c2/test-vectors.json has 200 rows, 63 with a 48-byte key. None has a 5,777- or 5,778-byte signature whose first byte is not 255: all five rows with that length use 255. No row uses a stateful first byte above 4,616 bytes; the longest are 4,615 bytes, or 4,616 with a hash type. test/functional/feature_tapscript_c2.py tests a stateful first byte only on a 100-byte item.

### Why it matters

An implementation that treats 5,777 or 5,778 bytes as stateless by length reproduces every vector verdict and error. It would charge 750 instead of 160 and could report a verification error rather than the size error, so the first byte's control of charge and size is untested.

## FND-196409 — Shared 0xc2 vectors omit 64-bit-width SHRINCS rejection at depths 33 to 255

- Severity: **informational** · Reviews: 3
- Full record: [FND-196409](https://shrincs.review/findings/FND-196409/)

Neither bip-tapscript-c2/test-vectors.json (200 rows) nor pq_script_assets.json (168 rows) includes a negative row at SHRINCSnet's 64-bit-width stateful length (S_64 or S_64+1) for depths 33-255, and no pinned unit or functional test rejects S_64 at depths 33-62.

### What is happening

This is a test-coverage gap in the tapscript 0xc2 vector and test suites, not a defect in SHRINCS itself. Neither bip-tapscript-c2/test-vectors.json (200 entries) nor src/test/data/pq_script_assets.json (168 entries) rejects a stateful signature at depth 33 through 255 with the older 64-bit index width. Depth-255 rows (both files) and depth-33 row 189 (test-vectors.json) reject a 64-bit-only verifier, but a dual-accepting verifier passes both files, and src/test/shrincs_tests.cpp checks 64-bit-width rejection only at depths 63, 64, 65, 70, and 255—leaving depths 33 through 62 untested.

### Why it matters

Yes, at informational severity: earlier drafts and SHRINCSnet use a 64-bit leaf index, so a verifier keeping 64-bit fallback passes all shared 0xc2 script vectors.

## FND-189076 — Shared cross-implementation cases never test the SHRINCS index, sum, or counter bounds

- Severity: **informational** · Reviews: 3
- Full record: [FND-189076](https://shrincs.review/findings/FND-189076/)

Shared pq_script_assets results: 104 cases (153 P-521 profile), 79 SHRINCS-named, none targeting leaf_index>=2^depth, sum!=240, or counter>255/=0; only depth-21 accept. Bounds exist in shrincs.cpp 300-304,365-370. Extends FND-186486/GRV-120248 to cross-impl.

### What is happening

This is about shared test cases, not SHRINCS itself. Two implementations run the same script cases and agree on every verdict, but no shared case targets any of those three bounds. The only index case is a valid signature at depth 21.

### Why it matters

Generic invalid-signature cases can be rejected for different internal reasons. Agreement there does not show the implementations agree at each bound, where a later change could split them.

## FND-196756 — No pinned 0xc2 vector or test mixes stateful and stateless SHRINCS checks in one leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-196756](https://shrincs.review/findings/FND-196756/)

In test-vectors.json (200 rows), pq_script_assets.json (168 rows) and PR 7 functional tests, the only two SHRINCS checks in one leaf are rows 43-45, both stateful; no leaf mixes 160 and 750 checks or has two stateless checks, so latching the first indicator charge passes all.

### What is happening

This is about the pins, not the node's arithmetic. No vector or functional test puts a stateful and a stateless SHRINCS check in one 0xc2 leaf. The only two-SHRINCS leaves are rows 43-45, both stateful with at least 821 units of slack. Exact-budget leaves (rows 37-40, mix_stateful, mix_stateless) hold one SHRINCS check. A verifier that fixed the weight from the first SHRINCS check for all later checks in the leaf, or reset the budget at each, would match all 368 JSON rows and the functional leaves.

### Why it matters

No node is wrong today. But the specification file is what another implementation tests against, and the functional tests guard this tree. A mixed-charge or budget-reset mistake would pass all of them and surface only on a crafted spend.
