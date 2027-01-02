# Reproduction — Add test vectors for all undefined key type bits in Wayscript

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `bip-wayscript-unknown-keytype-vectors.md`

## Cited source locations

- `bip-wayscript.md:116-142` (`Key types: defined and unknown key types, cost 0`) — FND-378984
- `bip-wayscript.md:150-207` (`Signature opcode steps 1-5 and element size limits`) — FND-378984
- `bip-wayscript.md:297-314` (`Reference Implementation (TK) and Test Vectors required list`) — FND-378984
- `bip-wayscript.md:407-423` (`Footnotes: bit 0x80 reserved for an encoding extension; unknown key types valid at cost 0`) — FND-378984
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript: leaf 0xc2 key dispatch by pubkey size`) — FND-378984
- `src/script/script.h:66-67` (`VALIDATION_WEIGHT_PER_SIGOP_PASSED = 50`) — FND-378984

## Suggested fix for FND-378984

Add `0x08`, `0x10`, `0x20` and `0x80` alone with non-empty *key_data*, and each with a component bit (such as
`0x81`), which catches tests that also demand a component bit.
