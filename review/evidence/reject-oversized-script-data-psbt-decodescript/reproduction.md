# Reproduction — Reject oversized control blocks in PSBT inputs and unspendable wrappers in decodescript

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/rpc/rawtransaction.cpp`

## Cited source locations

- `src/psbt.h:812-828` (`PSBTInput::Unserialize PSBT_IN_TAP_LEAF_SCRIPT case`) — FND-304908
- `src/script/interpreter.cpp:2212-2242` (`VerifyWitnessProgram control block maximum size checks`) — FND-304908
- `src/psbt.cpp:326-328` (`PSBTInput::FillSignatureData copies m_tap_scripts`) — FND-304908
- `src/rpc/rawtransaction.cpp:519-605` (`decodescript`) — FND-307678
- `src/script/solver.cpp:37-48` (`MatchPayToPubkey`) — FND-307678

## Suggested fix for FND-304908

Reject a leaf script key whose control block exceeds the maximum
size for its output type, mirroring the output tree depth check.

## Suggested fix for FND-307678

In `decodescript`, reject wrapping scripts with any push exceeding 520 bytes (or P2SH redeemScripts over 520 bytes) and reject wrapping `NONSTANDARD` scripts pairing 48-byte or 66-byte keys with `OP_CHECKSIG` or `OP_CHECKSIGVERIFY`.
