# Recorded evidence — Gate PSBT finalization on deployment flags and set sighash_type only after checks pass

Question: Should finalizepsbt, descriptorprocesspsbt and signrawtransactionwithkey use deployment-aware script flags, and should SignPSBTInput avoid mutating the input before its checks succeed?

## FND-323370 — Hashstone finalizepsbt and signrawtransactionwithkey unconditionally enable P2MR and TAPSCRIPT_C2

- Severity: **low** · Reviews: 3
- Full record: [FND-323370](https://shrincs.review/findings/FND-323370/)

In bitcoin-hashstone/bitcoin 50004e9dcfe7, finalizepsbt, descriptorprocesspsbt, and signrawtransactionwithkey verify against raw STANDARD_SCRIPT_VERIFY_FLAGS without checking DEPLOYMENT_HASHSTONE, returning complete:true for unbroadcastable spends.

### What is happening

Because `MANDATORY_SCRIPT_VERIFY_FLAGS` and `STANDARD_SCRIPT_VERIFY_FLAGS` in `src/policy/policy.h` unconditionally include `SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_TAPSCRIPT_C2`, `PSBTInputSignedAndVerified` (`src/psbt.cpp` lines 580, 582) and `DataFromTransaction` / `SignTransaction` (`src/script/sign.cpp` lines 871, 1077) verify with both flags enabled even when `DEPLOYMENT_HASHSTONE` is inactive. Consequently, `finalizepsbt`, `descriptorprocesspsbt`, and `signrawtransactionwithkey` return `{"complete": true, "hex": "..."}` on mainnet/testnet/signet for Taproot `0xc2` and P2MR spends that `sendrawtransaction` rejects.

### Why it matters

`PolicyScriptChecks` still blocks standard mempool relay before activation, preventing unwanted relay. However, wallet/RPC callers on mainnet, testnet, or signet receive `complete: true` (with zero errors) for transactions that fail `sendrawtransaction` and whose witnesses are unencumbered anyone-can-spend outputs under pre-activation consensus.

## FND-323762 — SignPSBTInput writes input.sighash_type before signature checks, poisoning PSBT state on error

- Severity: **low** · Reviews: 3
- Full record: [FND-323762](https://shrincs.review/findings/FND-323762/)

In bitcoin-hashstone/bitcoin b469e9c94093 (src/psbt.cpp:699-733), SignPSBTInput mutates input.sighash_type before checking existing signatures (L705-722) and witness requirements (L733). Failed calls leave the PSBT input poisoned, blocking Step-2 retry and FinalizePSBT.

### What is happening

Writing `input.sighash_type = sighash` at `src/psbt.cpp:701` before `L705-733` breaks error safety on the mutable `PartiallySignedTransaction&` parameter. If an input starts with `input.sighash_type == std::nullopt` and carries a default-sighash signature, a `SignPSBTInput` or `DescriptorScriptPubKeyMan::FillPSBT` (`src/wallet/scriptpubkeyman.cpp:1462`) call with a mismatched non-default sighash stamps `input.sighash_type` at `L701` before returning `PSBTError::SIGHASH_MISMATCH` at `L713`, `L717`, or `L720` without rollback. Retrying with the matching default sighash then fails at `L693`, and `FinalizePSBT` (`L811`) fails at `L713/L717/L720`. Separately, on a non-witness input carrying only `witness_utxo`, `L701` stamps `input.sighash_type` before `L733` returns `PSBTError::INCOMPLETE`, which `ProcessPSBT` (`src/rpc/rawtransaction.cpp:218`) and `FillPSBT` (`src/wallet/scriptpubkeyman.cpp:1463`) ignore.

### Why it matters

In-process callers retaining a `PartiallySignedTransaction` after `SIGHASH_MISMATCH` cannot retry or finalize that input unless they manually clear `input.sighash_type`, and RPC `ProcessPSBT` can emit a mutated `input.sighash_type` on the `INCOMPLETE` path. No key secrecy, signature unforgeability, or consensus validity property is broken.
