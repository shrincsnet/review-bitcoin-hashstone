# Reproduction — Add stack, cleanstack and P2SH-wrapped witness v2 vectors to pq_script_assets

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:3080-3317` (`P2MR leaf-version-0xc2 rows 100-110`) — FND-285349
- `src/test/data/pq_script_assets.json:5381-6399` (`row 114, the only SCRIPT_ERR_CLEANSTACK row (P2MR leaf 0xc0)`) — FND-285349
- `src/script/interpreter.cpp:2020-2027` (`RunWitnessScript cleanstack check`) — FND-285349
- `src/script/interpreter.cpp:2131-2147` (`ExecuteTapleaf leaf-version dispatch`) — FND-285349
- `src/script/interpreter.cpp:2032-2068` (`ExecuteWitnessScript TAPSCRIPT_C2 dispatch`) — FND-285349
- `src/script/interpreter.cpp:2222-2251` (`VerifyWitnessProgram P2MR branch`) — FND-285349
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets BOOST_AUTO_TEST_CASE`) — FND-285349
- `src/script/script_error.cpp:84-85` (`SCRIPT_ERR_CLEANSTACK message`) — FND-285349
- `test/functional/feature_p2mr.py:227-236` (`the only ERR_CLEANSTACK case (leaf 0xc0 secp)`) — FND-285349
- `src/test/data/pq_script_assets.json:1619-1625` (`row 77, c2/drop: 1001 initial elements (error at line 2637)`) — FND-291798
- `src/test/data/pq_script_assets.json:3341-3347` (`row 112, p2mr/secp: 1001 initial stack elements (error at line 4359)`) — FND-291798
- `src/test/data/pq_script_assets.json:5382-5388` (`row 114, p2mr/secp: 999 initial stack elements of 520 bytes run (error at line 6398)`) — FND-291798
- `src/script/interpreter.cpp:2052-2053` (`ExecuteWitnessScript, initial stack size check`) — FND-291798
- `src/script/interpreter.cpp:1333-1335` (`EvalScriptImpl, size limit after each opcode`) — FND-291798
- `src/script/interpreter.cpp:2019-2028` (`RunWitnessScript, exactly-one-item rule`) — FND-291798
- `src/script/script.h:48-49` (`MAX_STACK_SIZE`) — FND-291798
- `test/functional/feature_p2mr.py:227-236` (`P2MRTest.run_test, tapscript limits`) — FND-291798
- `test/functional/feature_tapscript_c2.py:468-468` (`c2/drop: 1001 initial elements`) — FND-291798
- `src/test/pq_script_assets_tests.cpp:69-122` (`pq_script_assets test case`) — FND-291798
- `contrib/hashstone-vectors/README.md:3-6` (`purpose of the shared file`) — FND-291798
- `contrib/hashstone-vectors/results/2026-12-21.json:148-167` (`recorded Core and rbitcoin results for the rows with 1001 and 999 initial elements`) — FND-291798
- `src/test/data/pq_script_assets.json:1038-1379` (`entries 49 to 64`) — FND-279620
- `src/test/data/pq_script_assets.json:1380-1498` (`entries 65 to 70`) — FND-279620
- `src/test/data/pq_script_assets.json:3166-3208` (`entries 104 and 105`) — FND-279620
- `test/functional/feature_tapscript_c2.py:262-299` (`leaves that move, copy and consume large elements`) — FND-279620
- `test/functional/feature_tapscript_c2.py:440-459` (`spends recorded with big and biggest`) — FND-279620
- `src/script/interpreter.cpp:475-525` (`SharedStackItem`) — FND-279620
- `src/script/interpreter.cpp:800-1004` (`EvalScriptImpl stack opcodes`) — FND-279620
- `src/test/large_stack_item_tests.cpp:122-206` (`repeated_hashes, truth_values, random_scripts`) — FND-279620
- `src/script/script.h:34-88` (`MAX_SCRIPT_ELEMENT_SIZE, MAX_TAPSCRIPT_C2_ELEMENT_SIZE`) — FND-279620
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets`) — FND-279620
- `test/functional/test_framework/script_assets.py:5-11` (`AssetDump`) — FND-279620
- `contrib/hashstone-vectors/native.py:157-210` (`observations, report`) — FND-279620
- `src/test/data/pq_script_assets.json` (`same blob as the rest pin`) — FND-279620
- `src/test/data/pq_script_assets.json` — FND-286646
- `src/script/interpreter.cpp:2222-2223` — FND-286646
- `src/test/pq_script_assets_tests.cpp:52-63` — FND-286646

## Suggested fix for FND-285349

Add a P2MR leaf version 0xc2 row whose signature checks succeed but whose script leaves two stack items, and record the cleanstack error. A two-item script such as a valid check followed by a push of true would exercise it.

## Suggested fix for FND-291798

Add three rows: 1000 initial items, the bottom one true, that a script of only drops reduces to one (valid); 1001 initial items reduced the same way (stack size error); and the existing 999-element row with one more item, where the key push makes 1001 (stack size error).

## Suggested fix for FND-279620

Run each leaf of entries 50 to 64 a second time with a 6,000-byte witness element and record those spends in the file, as entries 65 and 66 already do for OP_DUP and OP_DROP.

## Suggested fix for FND-286646

Add at least one vector to src/test/data/pq_script_assets.json with a P2SH prevout wrapping a 32-byte witness version 2 redeem script in a non-empty scriptSig, expecting success when upgradable witness programs are allowed.
