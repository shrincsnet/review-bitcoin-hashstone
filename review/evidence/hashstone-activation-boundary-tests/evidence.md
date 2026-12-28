# Recorded evidence — Test both Hashstone script flags and mempool rejection at the activation boundary

Question: Should a functional test pin the script flags and mempool behavior at heights H-1 and H of the Hashstone activation?

## FND-193907 — No test asserts both Hashstone flags at the activation height and the height below

- Severity: **informational** · Reviews: 3
- Full record: [FND-193907](https://shrincs.review/findings/FND-193907/)

No test sets HashstoneHeight and asserts both SCRIPT_VERIFY_P2MR and SCRIPT_VERIFY_TAPSCRIPT_C2 present at H and absent at H-1. rpc_blockchain.py checks both only at default-active heights 207/287; feature_p521_tapscript.py exercises only TAPSCRIPT_C2 at the boundary; P2MR is never exercised there.

### What is happening

This concerns the node's test suite, not the SHRINCS scheme. No checked test sets HashstoneHeight and checks both flags at the activation height and the height below it. The blockchain RPC test, lines 213-274, asserts both names only at default-active heights 207 and 287 on regtest (activation height 1, line 226), never below activation. The P-521 Tapscript test, lines 351-370, sets activation and exercises only TAPSCRIPT_C2 at those two heights through a Taproot output, never P2MR. The P2MR and Tapscript C2 tests, lines 282-291 and 480-486, set height 100000 and exercise only inactive spends far below it.

### Why it matters

If a later change split the single statement that sets both flags into two statements under separate height tests, the suite would still pass, allowing a height where only one flag is present although one deployment activates both.

## FND-192604 — No functional test asserts the mempool reject reason at the boundary tip

- Severity: **informational** · Reviews: 3
- Full record: [FND-192604](https://shrincs.review/findings/FND-192604/)

At the checked commit, feature_p521_tapscript.py submits a garbage P-521 0xc2 spend only in blocks at H-1 and H, while its only testmempoolaccept calls are far below H and while fully active. No functional test asserts the H-1 mempool refusal, so a one-block flag-boundary regression passes.

### What is happening

This is about the Bitcoin Hashstone node test suite, not the SHRINCS scheme. In feature_p521_tapscript.py the only testmempoolaccept calls are line 326, with the deployment long active, and line 347, at least 997 blocks below the activation height set at line 389. test_activation (lines 351-370) submits the garbage spend only in blocks at H-1 and H and never calls testmempoolaccept at tip H-1. The other hashstone activation tests use height 100000, and none asserts the H-1 rejection.

### Why it matters

A one-block shift of the script-flag boundary would change that rejection without any functional test failing, leaving the one height where block and mempool policy differ untested.
