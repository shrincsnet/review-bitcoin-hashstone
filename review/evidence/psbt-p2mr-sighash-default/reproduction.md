# Reproduction — Treat P2MR inputs like Taproot when checking PSBT sighash types

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/psbt.cpp:685-702` (`SignPSBTInput`) — FND-192770
- `src/psbt.h:630-635` (`PSBTInput::Unserialize PSBT_IN_SIGHASH`) — FND-192770
- `src/script/script.cpp:251-256` (`CScript::IsPayToTaproot`) — FND-192770
- `src/rpc/rawtransaction.cpp:207-221` (`ProcessPSBT`) — FND-192770
- `src/wallet/scriptpubkeyman.cpp:1393-1465` (`DescriptorScriptPubKeyMan::FillPSBT`) — FND-192770
- `src/script/interpreter.cpp:1856-1928` (`CheckSchnorrSignature CheckP521Signature CheckShrincsSignature`) — FND-192770
- `src/script/interpreter.cpp:2222-2251` (`VerifyWitnessProgram P2MR branch`) — FND-192770

## Suggested fix for FND-192770

Add a helper for witness version 2 P2MR (`OP_2` followed by 32 bytes) and include it alongside `IsPayToTaproot()` in both branches of `SignPSBTInput` (`src/psbt.cpp`, lines 690 and 699).
