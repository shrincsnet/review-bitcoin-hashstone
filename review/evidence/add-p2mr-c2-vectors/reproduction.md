# Reproduction — Add P2MR 0xc2 vectors for empty-stack spends, annex and exact budget

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `bip-tapscript-c2.md:95-103` — FND-198616
- `bip-tapscript-c2.md:114-120` — FND-198616
- `bip-tapscript-c2.md:493-518` — FND-198616
- `bip-tapscript-c2/test-vectors.json:70-77` — FND-198616
- `bip-tapscript-c2/test-vectors.json:88-98` — FND-198616
- `bip-tapscript-c2/test-vectors.json:152-153` — FND-198616
- `bip-tapscript-c2/test-vectors.json:197-201` — FND-198616
- `src/test/data/pq_script_assets.json:1448-1584` — FND-198616
- `src/test/data/pq_script_assets.json:2850-2865` — FND-198616
- `src/test/data/pq_script_assets.json:3087-3208` — FND-198616
- `src/test/data/pq_script_assets.json:5382-6398` — FND-198616
- `bip-tapscript-c2/test-vectors.json:88-98` (`p2mr/ rows 86-96: only budget failure is p2mr/reuse (L96, deficit -511); tightest pass p2mr/p521nofn`) — FND-188980
- `bip-tapscript-c2/test-vectors.json:39-42` (`c2/mix_stateful and c2/mix_stateless exact-budget pairs (P2TR only)`) — FND-188980
- `bip-tapscript-c2.md:247-255` (`Resource limits table: 0xc2 sigops budget = 50 + serialized witness size including CompactSize prefi`) — FND-188980
- `src/test/data/pq_script_assets.json:3252-3316` (`p2mr/reuse (row 108, L3252-3272) and p2mr/p521nofn (row 110, L3296-3316) in PR 7 script assets`) — FND-188980
- `test/functional/feature_p2mr.py:294-370` (`shrincs_keys and p521_keys: no P2MR exact-budget or SHRINCS budget-exhaustion test`) — FND-188980
- `src/script/interpreter.cpp:2133-2148` (`ExecuteTapleaf: shared P2TR/P2MR validation weight initialization via ::GetSerializeSize(witness)`) — FND-188980
- `bip-tapscript-c2/test-vectors.json:1-202` (`200 rows: 134 c2/, 50 p521/, 16 p2mr/; annex only in rows 136-139`) — FND-187427
- `test/functional/feature_p2mr.py:203-209` (`annex attempts on the secp 0xc0 and future 0xc4 leaves only`) — FND-187427
- `test/functional/feature_p2mr.py:294-325` (`shrincs_keys: 0xc2 leaves with no annex attempt`) — FND-187427
- `test/functional/feature_tapscript_c2.py:329-372` (`0xc2 SHRINCS attempts and relay checks, no annex`) — FND-187427
- `src/test/pq_script_assets_tests.cpp:85-121` (`row replay from pq_script_assets.json with flags only`) — FND-187427

## Suggested fix for FND-198616

Add a valid P2MR leaf-version-0xc2 row with script and control block only, and an invalid row whose script leaves the stack empty and names the cleanstack error.

## Suggested fix for FND-188980

Add an exact-budget (0 and -1) P2MR 0xc2 pair using a 5,777-byte stateless SHRINCS signature, plus a stateful SHRINCS or P-521 exact-budget P2MR pair, to both the specification vectors and the P2MR functional test.

## Suggested fix for FND-187427

Add a 0xc2 row or two carrying a 0x50 annex: one signed over the annex and
one signed as if none, with a budget boundary pair like rows 136-137, on both
the 48-byte SHRINCS and witness-v2 P2MR paths.
