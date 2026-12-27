# Changes and sources — Treat P2MR inputs like Taproot when checking PSBT sighash types

SignPSBTInput gates SIGHASH_DEFAULT on IsPayToTaproot(), which only matches OP_1. Unsigned P2MR inputs therefore fail with SIGHASH_MISMATCH in utxoupdatepsbt, descriptorprocesspsbt and FillPSBT, and an explicit SIGHASH_ALL is not recorded. Add a P2MR script-shape helper and use it in both branches.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Added a local helper that treats P2MR (OP_2 plus a 32-byte push) like Taproot, and used it in both sighash branches of SignPSBTInput so SIGHASH_DEFAULT is accepted and an explicit SIGHASH_ALL is recorded. | [FND-192770](https://shrincs.review/findings/FND-192770/) |