# Reproduction — Add a benchmark for repeated OP_EQUALVERIFY on distinct 6,000-byte items

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/bench/verify_script.cpp`

## Cited source locations

- `bip-tapscript-c2.md:139-140` — FND-193148
- `bip-tapscript-c2.md:257-274` — FND-193148
- `bip-tapscript-c2.md:401-404` — FND-193148
- `bip-tapscript-c2.md:537-552` — FND-193148
- `src/bench/verify_script.cpp:134-164` — FND-193148
- `test/functional/feature_tapscript_c2.py:228-230` — FND-193148
- `test/functional/feature_tapscript_c2.py:282-302` — FND-193148
- `test/functional/feature_p2mr.py:305-317` — FND-193148
- `src/test/data/pq_script_assets.json:998-1016` — FND-193148
- `src/test/data/pq_script_assets.json:1018-1036` — FND-193148
- `src/test/data/pq_script_assets.json:1211-1229` — FND-193148
- `src/test/data/pq_script_assets.json:1380-1398` — FND-193148
- `src/test/data/pq_script_assets.json:1441-1458` — FND-193148
- `src/test/pq_script_assets_tests.cpp:75-118` — FND-193148
- `src/test/large_stack_item_tests.cpp:100-116` — FND-193148
- `src/test/large_stack_item_tests.cpp:122-158` — FND-193148
- `src/test/large_stack_item_tests.cpp:162-206` — FND-193148
- `bip-tapscript-c2/test-vectors.json:163-168` — FND-193148

## Suggested fix for FND-193148

Add a benchmark in src/bench/verify_script with two separately stored, equal 6,000-byte witness items and a script repeating OP_2DUP OP_EQUALVERIFY, two script bytes per comparison, up to the block weight limit; report validation time and bytes compared. Add a fixed test executing the same loop and asserting its result.
