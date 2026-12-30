# Reproduction — Add OP_SIZE sign-pad vectors and empty-signature 0xc0 vectors for 48- and 66-byte keys

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:1018-1036` (`row 48, c2/size: the only OP_SIZE row below 1,000 bytes; script 82025802887551 on a 600-byte item`) — FND-342572
- `src/test/data/pq_script_assets.json:1441-1458` (`row 68, c2/push_max: PUSHDATA2 6000, OP_SIZE, PUSH2 7017, OP_EQUALVERIFY, OP_DROP, OP_1`) — FND-342572
- `src/script/interpreter.cpp:996-1003` (`case OP_SIZE: CScriptNum bn(stacktop(-1).size()); stack.push_back(bn.getvch())`) — FND-342572
- `src/script/interpreter.cpp:482-489` (`Data::Data creates the Memo only when bytes.size() > MAX_SCRIPT_ELEMENT_SIZE`) — FND-342572
- `src/script/script.h:34-34` (`MAX_SCRIPT_ELEMENT_SIZE = 520, the memo threshold`) — FND-342572
- `src/script/script.h:368-394` (`CScriptNum::serialize: for a positive value whose top byte is at or above 0x80, push the 0x00 sign b`) — FND-342572
- `src/test/large_stack_item_tests.cpp:97-121` (`Compare() appends OP_SIZE, the item size as an int64, OP_EQUALVERIFY to every compared spend`) — FND-342572
- `src/test/large_stack_item_tests.cpp:142-173` (`truth_values sizes 0, 1, 520, 521, 6000 and random_scripts SIZES: no 128..255 member`) — FND-342572
- `test/functional/test_framework/script_assets.py:5-10` (`the dump exists so that another implementation can check the same spends without a node`) — FND-342572
- `src/test/data/pq_script_assets.json:1-7490` (`All 168 rows: leaf version 0xc0 48/66-byte keys appear only in rows 78 and 139 with non-empty 0x01 s`) — FND-342937
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets harness replays every row and checks expected success/error, including empty-signat`) — FND-342937
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript: success = !sig.empty() L381; shrincs_key/p521_key only for TAPSCRIPT_C2 L379-`) — FND-342937
- `src/script/interpreter.cpp:2286-2293` (`VerifyScript checks top stack value; false leaves SCRIPT_ERR_EVAL_FALSE`) — FND-342937

## Suggested fix for FND-342572

Add spends in the shape of the 600-byte one, on items of 0, 128, 520 and 521 bytes, one expecting the two-byte 0x80 0x00 length, and 128 to the unit test's sizes.

## Suggested fix for FND-342937

Add rows whose leaf version 0xc0 script pushes a 48-byte key or a 66-byte key followed by OP_CHECKSIG and spends with an empty signature, expecting the script to fail because the check leaves false.
