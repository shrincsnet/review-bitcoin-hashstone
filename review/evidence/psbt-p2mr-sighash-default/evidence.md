# Recorded evidence — Treat P2MR inputs like Taproot when checking PSBT sighash types

Question: Should SignPSBTInput accept SIGHASH_DEFAULT and record explicit SIGHASH_ALL for P2MR (witness v2) inputs the same way it does for Taproot?

## FND-192770 — SignPSBTInput treats P2MR as non-Taproot, rejecting SIGHASH_DEFAULT and dropping explicit SIGHASH_ALL

- Severity: **low** · Reviews: 4
- Full record: [FND-192770](https://shrincs.review/findings/FND-192770/)

In bitcoin-hashstone/bitcoin b469e9c9, SignPSBTInput gates SIGHASH_DEFAULT on IsPayToTaproot() (OP_1 only), so utxoupdatepsbt, descriptorprocesspsbt, and FillPSBT abort with SIGHASH_MISMATCH on unsigned P2MR inputs carrying SIGHASH_DEFAULT and omit recording explicit SIGHASH_ALL.

### What is happening

This issue is in the Bitcoin Core PSBT integration for Pay-to-Merkle-Root (P2MR) outputs, not in the SHRINCS signature scheme itself. Because `CScript::IsPayToTaproot()` (`src/script/script.cpp`, lines 251–256) matches only witness version 1 (`OP_1`), `SignPSBTInput` treats witness version 2 P2MR outputs (`OP_2`) as non-Taproot. An unsigned P2MR input carrying `input.sighash_type = SIGHASH_DEFAULT` therefore fails with `SIGHASH_MISMATCH`, and requesting explicit `SIGHASH_ALL` leaves `input.sighash_type` unset on P2MR while setting it on Taproot.

### Why it matters

No funds are at risk and no invalid signature is accepted, because mismatches fail closed. However, default-sighash `descriptorprocesspsbt`, `DescriptorScriptPubKeyMan::FillPSBT`, and `utxoupdatepsbt` (which offers no `sighashtype` argument) abort on mixed PSBTs containing an unsigned P2MR input marked `SIGHASH_DEFAULT`, blocking UTXO updates and sibling-input signing. Requesting explicit `SIGHASH_ALL` also omits the constraint for external P2MR signers.
