# Reproduction — Add deterministic OP_PICK/OP_ROLL error cases and ScriptExecutionData comparison to large-stack tests

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/large_stack_item_tests.cpp`

## Cited source locations

- `src/test/large_stack_item_tests.cpp:162-206` — FND-193282
- `src/test/large_stack_item_tests.cpp:97-116` — FND-193282
- `test/functional/feature_tapscript_c2.py:286-299` — FND-193282
- `test/functional/feature_tapscript_c2.py:377-382` — FND-193282
- `test/functional/feature_tapscript_c2.py:441-449` — FND-193282
- `src/script/interpreter.cpp:946-962` — FND-193282
- `src/script/interpreter.cpp:1338-1341` — FND-193282
- `src/script/script.h:270-296` — FND-193282
- `src/test/data/pq_script_assets.json:1197-1207` — FND-193282
- `src/test/data/pq_script_assets.json:1325-1335` — FND-193282
- `bip-tapscript-c2/test-vectors.json:58` — FND-193282
- `bip-tapscript-c2/test-vectors.json:64` — FND-193282
- `src/test/large_stack_item_tests.cpp:50-116` — FND-193392
- `src/test/large_stack_item_tests.cpp:120-206` — FND-193392
- `src/script/interpreter.h:224-250` — FND-193392
- `src/script/interpreter.cpp:530-562` — FND-193392
- `src/script/interpreter.cpp:2133-2148` — FND-193392
- `src/script/interpreter.cpp:2222-2251` — FND-193392

## Suggested fix for FND-193282

Add deterministic 0xc2 cases for OP_PICK and OP_ROLL with a negative index, an index equal to the stack size, and a five-byte index, asserting SCRIPT_ERR_INVALID_STACK_OPERATION for the first two and SCRIPT_ERR_SCRIPTNUM for the third.

## Suggested fix for FND-193392

Have both runs return their ScriptExecutionData and compare every field, including initialization flags, after success and after failure. Initialize the reference execution data as VerifyWitnessProgram does, including tapleaf hash and annex presence, and add annex-bearing witnesses to the differential tests.
