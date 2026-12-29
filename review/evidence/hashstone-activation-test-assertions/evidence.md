# Recorded evidence — Tighten hashstone activation tests and add a submitpackage activation test

Question: Should the hashstone activation functional tests check mempool admission at H-1 before any restart, confirm the early spend is mined in block H-3, and cover submitpackage across activation?

## FND-299528 — Hashstone test restarts before checking mempool admission at H-1

- Severity: **informational** · Reviews: 3
- Full record: [FND-299528](https://shrincs.review/findings/FND-299528/)

The test checks c2_true at H-2, advances to H-1 and reads deployment status. It restarts before the first H-1 admission check, so a node that updates mempool policy only on startup could pass.

### What is happening

This concerns the Hashstone functional test. At H-2 the default-policy node refuses the valid c2_true spend. At H-1 the test reads deployment status, then restarts the node before asking about that spend again.

### Why it matters

A node could report the correct deployment status yet keep using its startup policy until restarted. Every admission check in this test could still pass.

A local regtest run of the node built from source at 50004e9d, reusing the test's own scaffolding, advanced the running default-policy node from H-2 to H-1 without a restart. The valid spends of both leaf versions moved from refused ("Witness version reserved for soft-fork upgrades") to allowed, the invalid ones stayed refused, and the verdicts matched those after a restart. The node behaves correctly today; the suggested assertion would pass now and would catch a regression.

## FND-306087 — Hashstone test does not assert the early spend is in block H - 3

- Severity: **informational** · Reviews: 3
- Full record: [FND-306087](https://shrincs.review/findings/FND-306087/)

The activation test sends a valid 0xc2 spend before activation, mines one block and checks only that the mempool is empty and the tip is H - 3. It never checks the early txid against that block, so removal without inclusion would also pass.

### What is happening

This finding is about the Hashstone functional test, not the SHRINCS scheme itself. The test discards the early transaction's txid and never fetches block H - 3. It checks mempool emptiness and height, but not that the txid appears in that block.

### Why it matters

A regression that removes the transaction without including it would satisfy both assertions. Later checks spend other outputs, so they do not repair the omission. This is a coverage gap; the pinned node is not shown to behave incorrectly.

## FND-273611 — No test submits a P2MR or 0xc2 package across hashstone activation

- Severity: **informational** · Reviews: 3
- Full record: [FND-273611](https://shrincs.review/findings/FND-273611/)

At b469e9c9, submitpackage routes each new package member through PolicyScriptChecks, applying the same pre-activation P2MR and TAPSCRIPT_C2 clearing as single acceptance. No test submits a P2MR or 0xc2 package before or after activation; feature_p2mr.py uses only singleton testmempoolaccept.

### What is happening

This is about the Bitcoin Hashstone node test suite, not the SHRINCS scheme. No test submits a package containing a P2MR or leaf-version-0xc2 spend, either before or after activation. feature_p2mr.py, feature_p521_tapscript.py and feature_tapscript_c2.py call testmempoolaccept with one transaction; none calls submitpackage. The package-oriented tests contain no P2MR or 0xc2 term.

### Why it matters

Package submission is a separate admission route through AcceptPackage, AcceptSubPackage and AcceptMultipleTransactionsInternal. Existing activation tests cover single-transaction acceptance only. A wrong implementation that skipped the per-member policy check on the package route, or used active flags before the deployment, would leave those tests passing.
