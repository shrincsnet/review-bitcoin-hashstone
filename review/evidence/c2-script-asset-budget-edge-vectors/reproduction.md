# Reproduction — Add 0xc2 script vectors for unknown-key CHECKSIG in dead branches and empty signatures at zero budget

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` — FND-285423
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-285423
- `bip-tapscript-c2.md:125-202` — FND-285423
- `src/script/interpreter.cpp:381-610` — FND-285423
- `src/test/data/pq_script_assets.json:7322-7342` (`p521/tapscript: an empty signature costs nothing with a budget of exactly 0 left`) — FND-290119
- `src/script/interpreter.cpp:368-425` (`EvalChecksigTapscript`) — FND-290119
- `src/test/data/pq_script_assets.json:373-392` (`c2/empty_ok: empty signature: false, no weight`) — FND-290119
- `test/functional/feature_tapscript_c2.py:361-433` (`empty_ok, add_num, unknown_false, pads and add2 spends in run_test`) — FND-290119
- `src/test/data/pq_script_assets.json:587-606` (`c2/unknown_false: 49-byte key, empty signature: false`) — FND-290119

## Suggested fix for FND-285423

Add a standard-flags success row with leaf OP_0 OP_IF, a non-empty signature push, a 49-byte key, OP_CHECKSIG, OP_ENDIF, OP_1 (so the skipped branch leaves only OP_1 on the stack under cleanstack). Add exact-budget variants that fail only if the dead check costs 50.

## Suggested fix for FND-290119

Add one row per key type: spend the budget down to exactly 0 with checks of an unknown key, then check an empty signature and expect success. No signing is needed.
