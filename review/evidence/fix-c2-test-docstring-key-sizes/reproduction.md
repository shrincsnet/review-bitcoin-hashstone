# Reproduction — Correct feature_tapscript_c2.py docstring to list 66-byte P-521 keys as known

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `test/functional/feature_tapscript_c2.py:5-16` (`module docstring`) — FND-197220
- `bip-tapscript-c2.md:152-159` (`Key size table`) — FND-197220
- `bip-tapscript-c2.md:192-202` (`Signature opcodes`) — FND-197220
- `bip-tapscript-c2.md:307-308` (`Leaf version contrast`) — FND-197220
- `test/functional/feature_p521_tapscript.py:5-10` (`module docstring`) — FND-197220
- `src/script/p521.h:14` (`P521_PUBKEY_SIZE`) — FND-197220
- `src/script/interpreter.cpp:378-411` (`EvalChecksigTapscript`) — FND-197220

## Suggested fix for FND-197220

List 66-byte P-521 keys alongside the 32-byte and 48-byte cases. Point readers to feature_p521_tapscript.py for those tests. Reserve the unknown category for other nonzero lengths and mention that an empty key fails.
