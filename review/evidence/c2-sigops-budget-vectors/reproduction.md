# Reproduction — Add 0xc2 sigops-budget boundary vectors for 50-unit and 750-unit charges

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `bip-tapscript-c2.md:154-159` — FND-191011
- `bip-tapscript-c2/test-vectors.json:39-42` — FND-191011
- `src/test/data/pq_script_assets.json:773-870` — FND-191011
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-191011
- `src/script/interpreter.cpp:378-397` — FND-191011
- `src/script/script.h:66-91` — FND-191011
- `bip-tapscript-c2.md:195-201` — FND-192321
- `bip-tapscript-c2.md:154-159` — FND-192321
- `src/script/interpreter.cpp:379-391` — FND-192321
- `bip-tapscript-c2/test-vectors.json:38` — FND-192321
- `src/test/data/pq_script_assets.json:759` — FND-192321
- `test/functional/feature_tapscript_c2.py:385-402` — FND-192321
- `bip-tapscript-c2.md:381-382` — FND-192321

## Suggested fix for FND-191011

Add a pair of leaf version 0xc2 spends with a non-empty 32-byte key check as the last charge, at exactly 0 remaining budget and one byte short, to both vector files and the asset replay, and state the covered charges in the c2 group description.

## Suggested fix for FND-192321

Add 0xc2 vectors with a valid BIP340 signature whose first byte is 255 at a budget below 750, or an unknown 33-byte key with a 255-led signature at an exact budget (pass) and one byte short (fail), to both vector files.
