# Recorded evidence — Add output-side tests for P2MR in IsStandardTx and RPC decoding

Question: Should deterministic tests pin how P2MR (witness v2, 32-byte) outputs are classified, created and displayed through IsStandardTx and the RPCs?

## FND-193038 — No direct IsStandardTx test covers a P2MR output, valid or malformed

- Severity: **informational** · Reviews: 3
- Full record: [FND-193038](https://shrincs.review/findings/FND-193038/)

At the pinned hashstone-rest commit, no pinned unit-test file calls IsStandardTx at all. P2MR outputs are covered only through Solver, so the output-side policy outcomes - valid 32-byte accepted, other-size version 2 accepted as unknown, malformed format rejected - are never exercised end to end.

### What is happening

No pinned unit-test file calls IsStandardTx at all - the census count is zero in all seven files - so none of the three output-side outcomes for a version 2 output is exercised through the policy entry point: valid P2MR accepted, wrong-size version 2 accepted as unknown, malformed version 2 rejected with reason scriptpubkey. Existing coverage stops at Solver classification, or works the input side (SpendsNonAnchorWitnessProg; P2MR spends in feature_p2mr.py).

### Why it matters

The pinned code produces the intended outcomes today, so this is informational. But two of the three outcomes are surprising - a wrong-size version 2 output is standard, a malformed-format one is not - and a future edit to IsStandard or the dust handling would change relay policy for these outputs with no unit test failing.

## FND-191803 — PSBT tests omit the P2MR output address and 0xc2 leaf version together in decodepsbt

- Severity: **informational** · Reviews: 3
- Full record: [FND-191803](https://shrincs.review/findings/FND-191803/)

Neither rpc_psbt.py nor psbt_wallet_tests.cpp checks a P2MR address and leaf_ver 194 on the same decoded output. The functional test checks whether an output tree exists. Its leaf version comparison reads input scripts.

### What is happening

The gap is in the Bitcoin Hashstone tests. Neither rpc_psbt.py nor psbt_wallet_tests.cpp checks both the address of a 32-byte witness version 2 output and the value 194 (0xc2) of its tree leaf in the RPC response.

### Why it matters

An output could still have a tree if the displayed leaf version changed. The test that checks for the tree would pass that assertion. The separate comparison of leaf versions reads inputs.

## FND-192602 — RPC tests omit deterministic 32-byte Bech32m v2 output creation

- Severity: **informational** · Reviews: 3
- Full record: [FND-192602](https://shrincs.review/findings/FND-192602/)

No deterministic test passes a 32-byte Bech32m witness-v2 address to createrawtransaction or sendtoaddress and checks the output script. The generic RPC fuzzer can synthesize v2 destinations but has no fixed vector or output assertion.

### What is happening

This finding concerns the Hashstone Bitcoin tests, not SHRINCS itself. No deterministic unit or functional test passes a 32-byte Bech32m witness-v2 address to `createrawtransaction` or `sendtoaddress` and asserts `OP_2` followed by that program. The generic RPC fuzzer can synthesize such a destination but checks no exact output.

### Why it matters

An RPC regression in address decoding or script construction could pass every deterministic test while lower-level destination and P2MR spend tests continue to pass. Fuzzing checks robustness, not the exact output script for a fixed address.

## FND-197584 — No integration fixture pins decoded type and address of a spent P2MR prevout

- Severity: **informational** · Reviews: 4
- Full record: [FND-197584](https://shrincs.review/findings/FND-197584/)

The node emits witness_v2_p2mr and a Bech32m address for a spent 32-byte version-2 prevout, but only the decodescript type is asserted. No test checks the full address or exercises the prevout object through getrawtransaction verbosity 2 or getblock verbosity 3.

### What is happening

This is a Bitcoin node test-coverage gap, not a SHRINCS defect. No integration fixture checks the decoded prevout object produced for a spent version-2, 32-byte witness program. The only test occurrence of witness_v2_p2mr is the decodescript type assertion; no test asserts the full Bech32m address, and no test decodes a P2MR spend through getrawtransaction verbosity 2 or getblock verbosity 3. The script-standard unit test checks only that the encoded address starts with bc1z.

### Why it matters

A regression in the unknown-witness address encoder or in prevout script serialization could change or drop the address field while every existing P2MR type and spend test still passes. Consumers reading prevout script details would then see a silent change.
