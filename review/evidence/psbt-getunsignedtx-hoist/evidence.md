# Recorded evidence — Build the unsigned transaction once per PSBT loop

Question: Should PSBT loops reuse a single unsigned CMutableTransaction instead of calling GetUnsignedTx() per input or output?

## FND-324685 — Per-item GetUnsignedTx() rebuilds full CMutableTransaction across PSBT RPC and wallet loops

- Severity: **low** · Reviews: 2
- Full record: [FND-324685](https://shrincs.review/findings/FND-324685/)

In bitcoin-hashstone/bitcoin (commit b469e9c9), SignPSBTInput, PSBTInputSignedAndVerified, and UpdatePSBTOutput call GetUnsignedTx() per PSBT item. On a 1.26 MB PSBT (12,000 inputs), FinalizePSBT takes 4,062.94 ms and node::AnalyzePSBT 7,593.77 ms versus 3.70 ms to decode.

### What is happening

PSBT loops in `FinalizePSBT` (`src/psbt.cpp:797-816`), `node::AnalyzePSBT` (`analyzepsbt`), `ProcessPSBT` (`src/rpc/rawtransaction.cpp:207-226`, called by `descriptorprocesspsbt`), and `CWallet::FillPSBT` / `DescriptorScriptPubKeyMan::FillPSBT` (`src/wallet/scriptpubkeyman.cpp:1398-1483`) invoke these helpers per input or output without sharing a hoisted unsigned transaction. `SignPSBTInput` invokes `GetUnsignedTx()` at `L646` before `PSBTInputSignedAndVerified` (`L652`) and before UTXO presence checks (`L664-683`), turning per-PSBT processing into `O(N * (N + M + |vout_scripts|))` work.

### Why it matters

Yes, at `low` severity as a defence-in-depth local CPU-amplification bug in PSBT RPC and wallet loops. On unmodified C++20 `-O2` code, a `1.26 MB` PSBT (`12,000` inputs, one `200 KB` output) decodes in `3.70-3.71 ms` yet takes `4,062.94 ms` in `FinalizePSBT` and `7,593.77 ms` in `node::AnalyzePSBT`.
