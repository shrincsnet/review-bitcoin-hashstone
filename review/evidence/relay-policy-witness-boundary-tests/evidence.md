# Recorded evidence — Add relay-policy boundary tests for witness item caps on P2MR and Taproot

Question: Should the relay-policy witness limits (5,778-byte 0xc2 items, 80-byte 0xc0 items, one-element witnesses, pre-activation reject reason) each have a directed functional or unit test on both P2MR and Taproot?

## FND-186596 — The 5,778-byte relay limit on 0xc2 witness items is tested on Taproot spends but never on a P2MR spend

- Severity: **informational** · Reviews: 3
- Full record: [FND-186596](https://shrincs.review/findings/FND-186596/)

IsWitnessStandard gives P2MR and Taproot one 5,778-byte cap on 0xc2 witness items, but only a Taproot output tests 5,778 and 5,779 bytes at relay. Changing the P2MR cap to 6,000 or to 5,777 passes feature_p2mr.py and feature_tapscript_c2.py; a P2MR boundary test fails both.

### What is happening

This is about the node's tests, not SHRINCS itself. The 5,778 and 5,779-byte relay checks run only on Taproot outputs. The output-type test checks 6,000 and 6,001 bytes in blocks, and relays only a 5,777-byte signature. If the limit for the new output type alone were raised to 6,000 or lowered to 5,777, every existing functional test would still pass.

### Why it matters

Today's code behaves correctly. But a later edit that split the two output types could stop a stateless signature with an explicit hash type from relaying, or let items above the stated limit relay, and no test would fail.

## FND-187248 — No test relays a 0xc2 leaf script over the 5,778-byte item cap; the script skip is untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-187248](https://shrincs.review/findings/FND-187248/)

IsWitnessStandard skips the leaf script when capping 0xc2 items at 5,778 bytes; consensus takes pushes to 6,000. The big-push leaves (6,007 and 6,010 bytes) run only in block tests, and relay-accepted 0xc2 spends use scripts of 135 bytes or less: no test asserts acceptance past the cap.

### What is happening

This is about the node's tests, not the SHRINCS specification. Of the three files the follow-up names, script_standard_tests.cpp and transaction_tests.cpp never call the witness-standardness check, and p2p_segwit.py, lines 1807-1819, asserts only legacy P2WSH limits. The refusal side is asserted once, feature_tapscript_c2.py, lines 368-369: a 5,778-byte item relays, a 5,779-byte item is refused, on a Taproot output. But no relay test expecting acceptance spends a leaf script over the cap: the big-push leaves (push_max, 6,010 bytes; push4, 6,007 bytes) run only in block tests, bypassing relay policy.

### Why it matters

The shipped code honours the boundary. A later edit that subjects the leaf script to the item cap flips no assertion that protects the intended acceptance: the only reacting line is push4's refusal-reason assertion (lines 457-458), an unrelated non-minimal-push rejection, and it stays silent for any script allowance at or above 6,007 bytes; then push_max would stop relaying unnoticed.

## FND-190648 — P2MR 0xc0 relay tests omit the accepted 80-byte item

- Severity: **informational** · Reviews: 3
- Full record: [FND-190648](https://shrincs.review/findings/FND-190648/)

feature_p2mr.py rejects an 81-byte item in a 0xc0 P2MR leaf at relay, but no stored test relays an 80-byte item there; its valid P2MR 0xc0 spend carries a 64-byte signature. Lowering the P2MR 0xc0 limit to 79 bytes passes every P2MR relay test.

### What is happening

This is about the node's functional tests, not SHRINCS itself. The P2MR test rejects an 81-byte item in a 0xc0 leaf of a P2MR output at relay, and its other P2MR relay spends carry a 64-byte signature or 0xc2 items. No stored test relays an 80-byte item in a 0xc0 leaf from a P2MR output, so tightening the P2MR limit below 80 bytes would not fail a test.

### Why it matters

The shipped code behaves correctly. The gap is test coverage: a later change that gave P2MR a lower 0xc0 item cap, for example 79 bytes, would still pass every functional test while blocking valid 65- to 80-byte tapscript witness items from P2MR outputs. The 80-byte boundary is pinned only on Taproot.

## FND-192588 — No pinned test fixes the pre-activation reject reason for an oversized 0xc2 item

- Severity: **informational** · Reviews: 3
- Full record: [FND-192588](https://shrincs.review/findings/FND-192588/)

Below Hashstone activation a leaf-0xc2 stack item over 5,778 bytes gets bad-witness-nonstandard from IsWitnessStandard before PolicyScriptChecks, but no pinned test submits such an item to testmempoolaccept below activation; a refactor could swap the reason silently.

### What is happening

This is about the pinned tests, not the scheme or the BIP text. Below the activation height, PreChecks rejects a leaf-version-0xc2 spend with an item over 5,778 bytes as bad-witness-nonstandard (src/validation[.]cpp, lines 893-894) before PolicyScriptChecks runs (line 1379). No pinned test sends such an oversized item to testmempoolaccept below the activation height: test/functional/feature_p2mr.py, lines 282-285 checks only a within-limits leaf-version-0xc0 spend; test/functional/feature_tapscript_c2.py, lines 480-485 checks a small item at relay and sends the 6,001-byte item only in a block; test/functional/feature_p521_tapscript.py, lines 337-349 uses one- and three-byte items.

### Why it matters

A change that moved IsWitnessStandard after the script checks, or applied its leaf-version-0xc2 limit only after activation, would change the reject reason seen by wallets and peers below the activation height without failing any pinned test. The shipped code still rejects the spend on both paths.

## FND-204980 — No directed test runs a one-element P2MR or 0x50-led witness through relay policy

- Severity: **informational** · Reviews: 3
- Full record: [FND-204980](https://shrincs.review/findings/FND-204980/)

At the reviewed node commit, the one-element P2MR case runs only in a block and a script vector, never through relay policy; no test gives P2MR or Taproot one witness element starting with 0x50. No listed fuzz target calls the policy check, and none asserts its result.

### What is happening

This is about the node's tests, not SHRINCS itself. feature_p2mr.py lines 244-254 send its one-element P2MR case only in a block; its relay checks lines 262-280 all carry a script and control block. The one-element asset vector runs only through script verification. No checked-in test gives P2MR or Taproot one element starting with 0x50, and the listed fuzz targets do not call the policy function.

### Why it matters

A policy version that took a lone 0x50-prefixed element for an annex, or rejected a one-element P2MR witness as nonstandard instead of leaving it to script validation, would not fail any directed check. On Taproot it would refuse relay of a valid key path spend whose signature begins with 0x50; on P2MR only the rejection reason changes. Today's code is correct; this is a coverage gap.
