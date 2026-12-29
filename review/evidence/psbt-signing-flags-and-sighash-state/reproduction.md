# Reproduction — Gate PSBT finalization on deployment flags and set sighash_type only after checks pass

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/policy/policy.h:102-131` (`MANDATORY_SCRIPT_VERIFY_FLAGS and STANDARD_SCRIPT_VERIFY_FLAGS unconditionally enabling P2MR and TAP`) — FND-323370
- `src/psbt.cpp:552-584` (`PSBTInputSignedAndVerified verifying against raw STANDARD_SCRIPT_VERIFY_FLAGS without checking DEPLO`) — FND-323370
- `src/script/sign.cpp:860-875` (`DataFromTransaction marking sigdata.complete = true under raw STANDARD_SCRIPT_VERIFY_FLAGS`) — FND-323370
- `src/script/sign.cpp:1065-1092` (`SignTransaction clearing input_errors and marking complete under raw STANDARD_SCRIPT_VERIFY_FLAGS`) — FND-323370
- `src/rpc/rawtransaction.cpp:805-818` (`signrawtransactionwithkey holding NodeContext while invoking un-gated SignTransaction`) — FND-323370
- `src/rpc/rawtransaction.cpp:1669-1724` (`finalizepsbt promising sendrawtransaction-broadcastable output while using un-gated FinalizeAndExtra`) — FND-323370
- `src/validation.cpp:1128-1140` (`MemPoolAccept::PolicyScriptChecks clearing P2MR and TAPSCRIPT_C2 when DEPLOYMENT_HASHSTONE is inacti`) — FND-323370
- `src/psbt.cpp:643-758` (`SignPSBTInput`) — FND-323762
- `src/psbt.cpp:797-816` (`FinalizePSBT`) — FND-323762
- `src/psbt.h:1639-1646` (`SignPSBTInput`) — FND-323762
- `src/wallet/scriptpubkeyman.cpp:1393-1467` (`DescriptorScriptPubKeyMan::FillPSBT`) — FND-323762
- `src/rpc/rawtransaction.cpp:210-226` (`ProcessPSBT`) — FND-323762

## Suggested fix for FND-323370

Compute active standard script flags from `ChainstateManager` (`DeploymentActiveAfter(tip, chainman, DEPLOYMENT_HASHSTONE)`) in `finalizepsbt`, `descriptorprocesspsbt`, `signrawtransactionwithkey`, and wallet PSBT/signing callers, and pass those flags into `SignTransaction`, `DataFromTransaction`, and `PSBTInputSignedAndVerified`.

## Suggested fix for FND-323762

Move the `input.sighash_type = sighash` block (`src/psbt.cpp:699-702`) after both the existing-signature checks (`L705-722`) and the `require_witness_sig` check (`L733`), immediately before `input.FromSignatureData(sigdata)` (`L738`).
