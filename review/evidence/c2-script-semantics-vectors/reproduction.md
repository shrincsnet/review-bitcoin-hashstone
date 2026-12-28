# Reproduction — Add 0xc2 vectors for OP_SUCCESSx stack limits, PICK/ROLL, large-item hashing and unexecuted multisig

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:108-115` (`validation steps 2.1 (OP_SUCCESSx succeeds, none of the rules below apply) and 3 (more than 1,000 in`) — FND-192875
- `bip-tapscript-c2.md:491-516` (`Test vectors section (contents of the c2/ group)`) — FND-192875
- `bip-tapscript-c2/test-vectors.json:75-79` (`entries 73 (c2/success_wins), 74 (c2/success_d2) and 77 (c2/drop, 1,001 initial elements)`) — FND-192875
- `src/test/data/pq_script_assets.json:1538-1576` (`entries 73 (c2/success_wins) and 74 (c2/success_d2)`) — FND-192875
- `src/test/data/pq_script_assets.json:1618-2638` (`entry 77 (c2/drop: 1001 initial elements, stack size error)`) — FND-192875
- `src/script/interpreter.cpp:2032-2053` (`ExecuteWitnessScript (OP_SUCCESSx scan, then the initial stack count)`) — FND-192875
- `src/script/interpreter.cpp:2133-2147` (`ExecuteTapleaf (selects TAPSCRIPT or TAPSCRIPT_C2, then calls ExecuteWitnessScript)`) — FND-192875
- `src/script/interpreter.h:219-219` (`IsTapscript (TAPSCRIPT and TAPSCRIPT_C2)`) — FND-192875
- `src/script/script.cpp:413-419` (`IsOpSuccess (no leaf version argument)`) — FND-192875
- `test/functional/feature_tapscript_c2.py:192-197` (`TapscriptC2Test.attempt (dumps every attempted spend)`) — FND-192875
- `test/functional/feature_tapscript_c2.py:463-468` (`success_wins, success_d2 and the 1,001-element drop attempt`) — FND-192875
- `test/functional/feature_taproot.py:1187-1215` (`OP_SUCCESSx spenders, including opsuccess/1001inputs (leaf version 0xc0)`) — FND-192875
- `test/functional/feature_taproot.py:1381-1418` (`dump_json_test (writes to TEST_DUMP_DIR with Taproot flags only)`) — FND-192875
- `test/functional/test_framework/script.py:864-878` (`taproot_tree_helper (leaf version 0xc0 unless a third tuple element names one)`) — FND-192875
- `test/functional/test_framework/script_assets.py:5-10` (`purpose of the dump: another implementation checks the same spends without a node`) — FND-192875
- `bip-tapscript-c2.md:127-142` — FND-193026
- `bip-tapscript-c2.md:247-274` — FND-193026
- `bip-tapscript-c2/test-vectors.json:58-58` — FND-193026
- `bip-tapscript-c2/test-vectors.json:64-64` — FND-193026
- `src/script/interpreter.cpp:475-527` — FND-193026
- `src/script/interpreter.cpp:946-962` — FND-193026
- `src/test/large_stack_item_tests.cpp:96-116` — FND-193026
- `src/test/large_stack_item_tests.cpp:162-206` — FND-193026
- `test/functional/feature_tapscript_c2.py:97-98` — FND-193026
- `test/functional/feature_tapscript_c2.py:281-299` — FND-193026
- `test/functional/feature_tapscript_c2.py:441-450` — FND-193026
- `src/test/data/pq_script_assets.json:1190-1208` — FND-193026
- `src/test/data/pq_script_assets.json:1318-1336` — FND-193026
- `src/test/script_tests.cpp:1722-1730` — FND-193026
- `bip-tapscript-c2.md:137-138` — FND-193103
- `bip-tapscript-c2.md:259-269` — FND-193103
- `test/functional/feature_tapscript_c2.py:97-98` — FND-193103
- `test/functional/feature_tapscript_c2.py:262-282` — FND-193103
- `test/functional/feature_tapscript_c2.py:145-160` — FND-193103
- `test/functional/feature_tapscript_c2.py:192-200` — FND-193103
- `test/functional/feature_tapscript_c2.py:440-449` — FND-193103
- `test/functional/feature_p2mr.py:295-317` — FND-193103
- `test/functional/feature_p521_tapscript.py:1-396` — FND-193103
- `test/functional/feature_taproot.py:1-1916` — FND-193103
- `test/functional/p2p_segwit.py:1-2066` — FND-193103
- `test/functional/rpc_blockchain.py:1-771` — FND-193103
- `test/functional/test_framework/script.py:234-238` — FND-193103
- `test/functional/test_framework/script.py:354-358` — FND-193103
- `src/test/large_stack_item_tests.cpp:122-139` — FND-193103
- `src/script/interpreter.cpp:447-462` — FND-193103
- `src/script/interpreter.cpp:475-524` — FND-193103
- `src/script/interpreter.cpp:1145-1158` — FND-193103
- `bip-tapscript-c2.md:125-132` (`Script execution: BIP342 rules with two modifications; every other opcode keeps its BIP342 definitio`) — FND-193649
- `bip-tapscript-c2.md:509-514` (`c2/ vector group: covers a push in an unexecuted branch and the inherited BIP342 rules`) — FND-193649
- `bip-tapscript-c2/test-vectors.json:77` (`entry 75 c2/multisig, script 000000ae, executed, the only multisig leaf`) — FND-193649
- `src/test/data/pq_script_assets.json:1584-1591` (`entry 75 c2/multisig, script 000000ae, executed, the only multisig leaf`) — FND-193649
- `src/script/interpreter.cpp:584-610` (`disabled opcodes rejected even when unexecuted (0xae/0xaf not listed); opcode switch entered only wh`) — FND-193649
- `src/script/interpreter.cpp:1217-1220` (`OP_CHECKMULTISIG(VERIFY): SCRIPT_ERR_TAPSCRIPT_CHECKMULTISIG for any tapscript sigversion`) — FND-193649
- `test/functional/feature_tapscript_c2.py:308` (`multisig leaf OP_0 OP_0 OP_0 OP_CHECKMULTISIG, executed (expected failure at line 466)`) — FND-193649
- `test/functional/feature_taproot.py:1053-1055` (`leaf 0xc0 disabled_checkmultisig(verify) spenders, executed only`) — FND-193649
- `src/test/large_stack_item_tests.cpp:162-206` (`random_scripts: random opcodes incl. OP_CHECKMULTISIG and OP_IF, compared between two entry points o`) — FND-193649

## Suggested fix for FND-192875

Add a valid 0xc2 spend whose leaf is a single OP_SUCCESSx and whose stack holds 1,001 empty elements, next to the existing 1,001-element failure, and dump it to both vector files. The second script computes it, plus two related entries.

## Suggested fix for FND-193026

Add fixed 0xc2 vectors and functional leaves for both opcodes at index 0 and the deepest valid index, with 521- and 6,000-byte items. Hash and truth-test the moved item afterward and leave an explicit result. Assert in a unit test that it shares the same memo.

## Suggested fix for FND-193103

Add a leaf to test/functional/feature_tapscript_c2.py that hashes a 521-byte or larger element with OP_RIPEMD160, OP_SHA1, OP_HASH160, and OP_HASH256, checks each digest with OP_EQUAL, and submits the spend in a block.

## Suggested fix for FND-193649

Add 0xc2 vectors and functional cases with the leaf OP_0 OP_IF OP_CHECKMULTISIG OP_ENDIF OP_1 (00 63 ae 68 51), expected to succeed, and its OP_CHECKMULTISIGVERIFY twin. Pair each with OP_1 for OP_0 (51 63 ae 68 51), failing with the tapscript multisig error. No signature is needed.
