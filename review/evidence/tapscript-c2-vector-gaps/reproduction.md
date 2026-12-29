# Reproduction — Add 0xc2 vectors for untaken OP_IF, x = p secp256k1 key and exact mixed-key weight, and name the OP_VERIFY timing item

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/tapscript_c2_tests.cpp`

## Cited source locations

- `bip-tapscript-c2.md:105-121` — FND-325051
- `bip-tapscript-c2.md:125-132` — FND-325051
- `bip-tapscript-c2.md:188-203` — FND-325051
- `bip-tapscript-c2.md:251-255` — FND-325051
- `bip-tapscript-c2.md:381-382` — FND-325051
- `bip-tapscript-c2/test-vectors.json:78-78` — FND-325051
- `bip-tapscript-c2/test-vectors.json:152-153` — FND-325051
- `src/script/interpreter.cpp:368-423` — FND-325051
- `src/script/interpreter.cpp:560-611` — FND-325051
- `src/script/interpreter.cpp:1171-1215` — FND-325051
- `src/script/interpreter.cpp:1905-1927` — FND-325051
- `src/script/interpreter.cpp:2032-2054` — FND-325051
- `src/script/interpreter.cpp:2131-2147` — FND-325051
- `src/script/interpreter.cpp:2385-2399` — FND-325051
- `src/script/script.h:66-91` — FND-325051
- `src/crypto/shrincs.cpp:343-387` — FND-325051
- `src/test/data/pq_script_assets.json:1604-1616` — FND-325051
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-325051
- `test/functional/feature_tapscript_c2.py:265-320` — FND-325051
- `test/functional/feature_tapscript_c2.py:400-423` — FND-325051
- `src/test/large_stack_item_tests.cpp:35-48` — FND-325051
- `src/test/large_stack_item_tests.cpp:162-206` — FND-325051
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-317570
- `bip-tapscript-c2.md:152-224` — FND-317570
- `src/script/interpreter.cpp:378-404` — FND-317570
- `src/test/tapscript_c2_tests.cpp:150-289` — FND-317570
- `src/test/data/pq_script_assets.json:1-7490` — FND-317570
- `src/script/interpreter.cpp:394-452` — FND-317570
- `src/test/p2mr_tests.cpp:61-105` — FND-317570
- `impl/shrincs.py:1884-1896` — FND-317570
- `include/shrincs.h:69-79` — FND-317570
- `src/test/fuzz/tapscript_c2.cpp:126-181` — FND-302699
- `src/script/interpreter.cpp:368-397` — FND-302699
- `src/script/script.h:66-91` — FND-302699
- `src/test/tapscript_c2_tests.cpp:148-211` — FND-302699
- `bip-tapscript-c2.md:150-201` — FND-302699
- `bip-tapscript-c2/test-vectors.json:192-198` — FND-302699
- `bip-tapscript-c2.md:537-552` (`Reference implementation timing table, OP_VERIFY row L550 and OP_IFDUP on zeros row L551`) — FND-319861
- `bip-tapscript-c2.md:257-275` (`Implementation assumption, item 2: truth value computed at most once per element`) — FND-319861
- `src/script/interpreter.cpp:53-66` (`CastToBool`) — FND-319861
- `src/script/interpreter.cpp:475-527` (`SharedStackItem (eager truth value at L488, CastToBool at L512-515)`) — FND-319861
- `src/script/interpreter.cpp:780-792` (`EvalScriptImpl, OP_VERIFY`) — FND-319861
- `src/script/interpreter.cpp:2063-2067` (`ExecuteWitnessScript: SharedStackItem stack only for TAPSCRIPT_C2`) — FND-319861

## Suggested fix for FND-325051

Add fixed-expectation vectors with an untaken OP_IF branch holding a 48-byte key and a stateless signature, and with an invalid 5777-byte signature there. Pair the first with executed checks that leave the budget below 750.

## Suggested fix for FND-317570

Add the same pair for secp256k1. Keep the key and script fixed. Expect success for an empty signature and script failure for the 64-byte control below.

## Suggested fix for FND-302699

Add a test script checking a 32-, 48- (both indicators) and 66-byte key in one leaf at the exact summed charge (411 stateful, 1001 stateless) and one less, asserting success and SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT, and seed the shared-stack fuzzer.

## Suggested fix for FND-319861

Name the item in the row, as the OP_IFDUP row does, for example "OP_VERIFY on zeros ending in 0x01", or
publish the script and item behind each row.
