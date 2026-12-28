# Recorded evidence — Preserve existing P2MR witnesses when signing transactions

Question: Should ProduceSignature keep an already-complete P2MR witness that it cannot regenerate, as it does for Taproot, instead of clearing it?

## FND-186001 — ProduceSignature clears pre-signed P2MR witnesses in SignTransaction

- Severity: **low** · Reviews: 4
- Full record: [FND-186001](https://shrincs.review/findings/FND-186001/)

In bitcoin-hashstone/bitcoin, DataFromTransaction calls VerifyScript without txdata so signature-bearing P2MR inputs return incomplete; ProduceSignature omits WITNESS_V2_P2MR from its line 805 witness-preserving branch and clears sigdata.scriptWitness, wiping valid witnesses.

### What is happening

This finding is about `bitcoin-hashstone/bitcoin`, not the SHRINCS signature scheme itself. When `SignTransaction` (`src/script/sign.cpp`, lines 1032–1093, called by `signrawtransactionwithkey` or `signrawtransactionwithwallet`) processes a transaction with a pre-signed P2MR input whose leaf checks a non-empty Schnorr, P-521, or SHRINCS signature, `DataFromTransaction` (lines 869–874) calls `VerifyScript` without `PrecomputedTransactionData`. Because `GenericTransactionSignatureChecker` requires `txdata` for all three checks (`src/script/interpreter.cpp`, lines 1875, 1897, 1922), `DataFromTransaction` returns `complete = false` and `witness = false`. `ProduceSignature` skips line 805 because `WITNESS_V2_P2MR` is omitted, clears `sigdata.scriptWitness` at line 815, and `UpdateInput` (line 1068) erases the witness before line 1077 verifies it.

### Why it matters

Yes. In mixed-input workflows where an external signer produces a P2MR witness first and the node signs another input, `SignTransaction` strips the valid P2MR witness and reports `SCRIPT_ERR_WITNESS_PROGRAM_WITNESS_EMPTY`. For one-time stateful SHRINCS signatures without a separate copy, discarding the witness wastes that stateful SHRINCS signature.

## FND-197551 — bitcoin-tx sign empties the witness of an already signed P2MR input and prints the transaction with no error

- Severity: **low** · Reviews: 3
- Full record: [FND-197551](https://shrincs.review/findings/FND-197551/)

At b469e9c9, the sign command of bitcoin-tx replaces the complete witness of a signed P2MR input with an empty one when its leaf checks a non-empty signature, and reports nothing: its missing-amount guard tests the witness after it was emptied. Nodes reject the result.

### What is happening

P2MR inputs get no such care. Before signing, the tool checks the existing witness without the spent-output data that P2MR signatures need, so a signed P2MR input never counts as complete. The signer then refuses P2MR and empties the witness, and the tool writes the empty witness back. It prints the transaction and reports nothing. Its check for a missing amount looks at the witness after it was emptied, so that check never fires for such an input.

### Why it matters

A little. Someone who signs their P2MR input first and then uses the tool to sign another input gets back a transaction that nodes reject, with no warning. Their own signed copy is unchanged, so nothing is lost for good, but the cause is hard to find.

## FND-196616 — No test asserts unchanged witness bytes for an already-valid Taproot or P2MR input

- Severity: **informational** · Reviews: 3
- Full record: [FND-196616](https://shrincs.review/findings/FND-196616/)

At PR 7, P2WPKH and P2WSH tests pass valid witnesses the signing provider cannot reproduce but check only completion or relay acceptance. No Taproot key-path, script-path or P2MR test passes a pre-signed witness to SignTransaction, and none asserts it stays byte-identical.

### What is happening

This is a test-coverage gap in the node implementation, not a signature-scheme defect. No test passes SignTransaction, signrawtransactionwithkey or signrawtransactionwithwallet an already-valid Taproot key path, Taproot script path or P2MR witness the signing provider cannot produce. P2WPKH and P2WSH have such cases using cross-wallet signing and keyless CSV/CLTV scripts, but check only completion or relay acceptance. The only full-hex comparison re-signs a wallet-owned P2WPKH input the same key store reproduces.

### Why it matters

A regression that rewrites or clears a finished witness without invalidating the transaction would pass the completion and relay checks for P2WPKH and P2WSH. Taproot key path, Taproot script path and P2MR preservation have no test that would notice a regression, including P2MR witness clearing in the same signing path.
