# Reproduction — Clarify BIP 360 unencumbered outputs, P2SH collision cost and 0xC2 leaf-version handling

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`

## Cited source locations

- `bip-0360.mediawiki:219-254` (`BIP 360 script validation definition and Compatibility with BIP 141`) — FND-187402
- `src/script/interpreter.cpp:2222-2260` (`P2MR branch requires native !is_p2sh 32-byte v2 program`) — FND-187402
- `bip-0360.mediawiki:221-239` (`P2MR validation and future leaf versions non-0xC0 must succeed`) — FND-192589
- `bip-0360.mediawiki:398-414` (`BIP 360 changelog latest 0.13.0 no 0xC2 mention`) — FND-192589
- `bip-tapscript-c2.md:15-30` (`Leaf 0xc2 defined as BIP342 plus three changes`) — FND-192589
- `bip-tapscript-c2.md:434-454` (`After activation 0xc2 follows these rules; other spends unaffected`) — FND-192589
- `bip-tapscript-c2.md:485-502` (`Deployment TBD, one hashstone deployment; test vector flags`) — FND-192589
- `src/script/interpreter.cpp:2133-2148` (`ExecuteTapleaf dispatches 0xc2 only with SCRIPT_VERIFY_TAPSCRIPT_C2`) — FND-192589
- `src/validation.cpp:2365-2373` (`GetBlockScriptFlags sets P2MR and TAPSCRIPT_C2 together`) — FND-192589

## Suggested fix for FND-187402

Add BIP 341's unencumbered-outputs sentence beside the L221 definition, and add the footnote: only native version 2 32-byte outputs are P2MR; P2SH wrapping uses a 160-bit hash, giving 2^80 classical and about 2^53.3 quantum collision work (2^64 with classical memory), below the 128-bit goal. No code change is requested.

## Suggested fix for FND-192589

State explicitly that 0xC2 is a defined leaf version outside the "future leaf versions (non-0xC0)" sentence, cite or amend BIP 360 line 239 in the 0xc2 specification, and normatively specify the activation flag and deployment behavior (including pre-activation handling).
