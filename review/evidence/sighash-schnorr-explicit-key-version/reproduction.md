# Reproduction — Require explicit key_version for 0xc2 in SignatureHashSchnorr

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.h`

## Cited source locations

- `src/script/interpreter.h:341-345` — FND-335140
- `src/script/interpreter.cpp:1602-1616` — FND-335140
- `src/script/interpreter.cpp:1676-1684` — FND-335140
- `src/script/interpreter.cpp:1855-1928` — FND-335140
- `src/script/interpreter.cpp:368-411` — FND-335140
- `src/script/sign.cpp:84-106` — FND-335140
- `bip-tapscript-c2.md:150-159` — FND-335140
- `bip-tapscript-c2.md:225-240` — FND-335140
- `test/functional/feature_tapscript_c2.py:355-360` — FND-335140
- `test/functional/feature_p521_tapscript.py:248-257` — FND-335140

## Suggested fix for FND-335140

Pass the key type or key length into the helper and check key_version against the table, or require the argument explicitly for 0xc2 callers so the existing verifier checkers can share one checked mapping.
