# Reproduction — Expose P2MR and TAPSCRIPT_C2 verification flags in libbitcoinkernel

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/kernel/bitcoinkernel.cpp`
- `src/kernel/bitcoinkernel.h`

## Cited source locations

- `src/script/interpreter.h:149-160` (`script_verify_flag_name (SCRIPT_VERIFY_P2MR, SCRIPT_VERIFY_TAPSCRIPT_C2)`) — FND-192970
- `src/script/interpreter.cpp:2133-2260` (`ExecuteTapleaf and VerifyWitnessProgram`) — FND-192970
- `src/validation.cpp:2316-2379` (`GetAllConsensusScriptFlags and GetBlockScriptFlags`) — FND-192970

## Suggested fix for FND-192970

Expose both flags in the kernel library's public flag mask, include them in the all-flags bitmask, require spent outputs whenever Pay-to-Merkle-Root is enabled, and add kernel tests rejecting invalid Pay-to-Merkle-Root and `0xc2` spends.
