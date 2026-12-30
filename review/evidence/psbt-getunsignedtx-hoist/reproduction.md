# Reproduction — Build the unsigned transaction once per PSBT loop

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/psbt.cpp:120-144` (`PartiallySignedTransaction::GetUnsignedTx`) — FND-324685
- `src/psbt.cpp:552-584` (`PSBTInputSignedAndVerified`) — FND-324685
- `src/psbt.cpp:597-620` (`UpdatePSBTOutput`) — FND-324685
- `src/psbt.cpp:643-732` (`SignPSBTInput`) — FND-324685
- `src/psbt.cpp:797-830` (`FinalizePSBT`) — FND-324685
- `src/rpc/rawtransaction.cpp:155-232` (`ProcessPSBT`) — FND-324685
- `src/rpc/rawtransaction.cpp:1669-1706` (`finalizepsbt`) — FND-324685
- `src/rpc/rawtransaction.cpp:1969-2023` (`analyzepsbt`) — FND-324685
- `src/rpc/rawtransaction.cpp:2079-2164` (`descriptorprocesspsbt`) — FND-324685
- `src/wallet/scriptpubkeyman.cpp:1393-1486` (`DescriptorScriptPubKeyMan::FillPSBT`) — FND-324685

## Suggested fix for FND-324685

Reserve `vin` and `vout` in `GetUnsignedTx()`, hoist one unmodified `const CMutableTransaction` per PSBT loop and pass it by `const&` into `SignPSBTInput` and `PSBTInputSignedAndVerified` (while keeping `SignPSBTInput` calls intact so sighash validation, existing-signature handling, and `n_signed` semantics are preserved), check UTXO presence before constructing any fallback transaction, and read `psbt.outputs.at(index)` directly in `UpdatePSBTOutput`.
