# Reproduction — Add OP_SUCCESSx vectors for P2MR, annex combinations and the full opcode range

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:92-121` (`Leaf 0xc2 validation ordering: BIP341/360 annex parsing before OP_SUCCESSx scan and stack/execution `) — FND-189161
- `bip-tapscript-c2/test-vectors.json:75-141` (`OP_SUCCESSx rows (73, 74, 82) carry no annex; annex rows (136-139) carry no OP_SUCCESSx`) — FND-189161
- `src/test/data/pq_script_assets.json:1538-7428` (`OP_SUCCESSx rows (73, 74, 82) and annex rows (94-96, 161-164) never overlap`) — FND-189161
- `src/script/interpreter.cpp:2032-2252` (`VerifyWitnessProgram annex stripping before ExecuteTapleaf and ExecuteWitnessScript IsOpSuccess scan`) — FND-189161
- `test/functional/feature_tapscript_c2.py:305-478` (`success_wins, success_d2, and c0_success tests without annex`) — FND-189161
- `test/functional/feature_p521_tapscript.py:304-315` (`P-521 leaf-0xc2 annex tests without OP_SUCCESSx`) — FND-189161
- `test/functional/feature_p2mr.py:203-279` (`P2MR annex tests limited to leaf 0xc0, leaf 0xc4, and two-element short witness, without OP_SUCCESSx`) — FND-189161
- `bip-tapscript-c2.md:92-120` (`Specification applicability to BIP341 Taproot and BIP360 P2MR spends and required step order (step 2`) — FND-189846
- `bip-tapscript-c2.md:465-466` (`Policy note: undefined OP_SUCCESSx opcodes should be discouraged in 0xc2 leaves as in 0xc0 leaves`) — FND-189846
- `bip-0360.mediawiki:167-167` (`Design motivation naming OP_SUCCESSx as the tapscript upgrade path enabled by P2MR`) — FND-189846
- `bip-tapscript-c2/test-vectors.json:75-84` (`Only OP_SUCCESSx entries in the 200-row corpus: P2TR rows 73 (c2/success_wins, line 75), 74 (c2/succ`) — FND-189846
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1-20` (`BIP360 P2MR spending vectors (3 scriptPathSpending + 11 invalidSpending): zero scripts contain OP_SU`) — FND-189846
- `src/test/data/pq_script_assets.json:1538-1576` (`P2TR c2/success_wins (index 73, lines 1538-1557) and c2/success_d2 (index 74, lines 1558-1576); alon`) — FND-189846
- `src/test/pq_script_assets_tests.cpp:79-121` (`pq_script_assets test harness replays JSON entries only without synthesizing P2MR OP_SUCCESSx cases`) — FND-189846
- `test/functional/feature_p2mr.py:228-326` (`P2MR consensus stack-limit and 0xc2 leaf tests (lines 228-237 and 295-326) test 521/6,000/6,001-byte`) — FND-189846
- `test/functional/feature_tapscript_c2.py:305-327` (`OP_SUCCESSx leaves (success_wins, success_d2, c0_success) are placed only in a P2TR tree via taproot`) — FND-189846
- `src/test/large_stack_item_tests.cpp:162-196` (`random_scripts spends P2MR 0xc2 leaves using STACK_OPS and OTHER_OPS containing no OP_SUCCESSx opcod`) — FND-189846
- `src/script/interpreter.cpp:2034-2060` (`ExecuteWitnessScript runs the IsOpSuccess scan before MAX_STACK_SIZE (line 2053) and MaxScriptElemen`) — FND-189846
- `bip-0360.mediawiki:224-239` (`Normative P2MR script-path validation invoking BIP342 script execution rules (including OP_SUCCESSx)`) — FND-189846
- `bip-tapscript-c2.md:109-111` (`step 2.1: the BIP342 OP_SUCCESSx set succeeds in leaf 0xc2`) — FND-192346
- `bip-tapscript-c2.md:294-297` (`0xc2 keeps the same OP_SUCCESSx set as 0xc0`) — FND-192346
- `bip-tapscript-c2.md:491-515` (`Test vectors section; the c2/ group includes the inherited BIP342 rules`) — FND-192346
- `bip-tapscript-c2/test-vectors.json:75-85` (`entries 73 (OP_SUCCESS187) and 74 (OP_SUCCESS210), the only 0xc2 OP_SUCCESSx entries; entry 82 is 0x`) — FND-192346
- `src/test/data/pq_script_assets.json:1545-1565` (`entries 73 and 74, the only 0xc2 OP_SUCCESSx entries (0xc0 entry 82 at line 2719)`) — FND-192346
- `src/script/interpreter.cpp:2034-2049` (`ExecuteWitnessScript: one OP_SUCCESSx pre-scan for every IsTapscript sigversion (0xc0 and 0xc2)`) — FND-192346
- `src/script/interpreter.cpp:1329-1330` (`EvalScript default case: an executed opcode without a case, such as 0x50, fails with SCRIPT_ERR_BAD_`) — FND-192346
- `src/script/script.cpp:413-419` (`IsOpSuccess: the step 2.1 set, no leaf-version argument`) — FND-192346
- `test/functional/feature_tapscript_c2.py:305-313` (`the only OP_SUCCESSx leaves: success_wins (0xbb), success_d2 (0xd2), c0_success (0xd2 in 0xc0)`) — FND-192346
- `test/functional/feature_taproot.py:1157-1216` (`unknown-leaf loop skips 0xc2; OP_SUCCESSx loop over all 87 values uses 2-tuple (0xc0) leaves`) — FND-192346
- `test/functional/test_framework/script.py:864-880` (`taproot_tree_helper: a 2-tuple leaf gets LEAF_VERSION_TAPSCRIPT (0xc0)`) — FND-192346
- `test/functional/test_framework/script_assets.py:7-10` (`recorded spends are meant for another implementation to check without a node`) — FND-192346

## Suggested fix for FND-189161

Add vectors and functional tests for: a valid Taproot leaf-0xc2 `OP_SUCCESSx` spend with a 0x50 annex and an oversized (>6,000-byte) stack item (plus its rejection under standard relay policy discouraging `OP_SUCCESSx`); a valid P2MR leaf-0xc2 `OP_SUCCESSx` spend with a 0x50 annex; and a two-element P2MR `[OP_SUCCESSx script, 0x50]` witness verifying rejection before leaf decoding.

## Suggested fix for FND-189846

Add P2MR `0xc2` and `0xc0` cases in `feature_p2mr.py` (regenerating `pq_script_assets.json` and `test-vectors.json`) pairing `OP_SUCCESS187` with a 6,001-byte initial element (valid in blocks) and verifying `OP_SUCCESS210` relay rejection.

## Suggested fix for FND-192346

Add 0xc2 spends whose leaf script is 80, and one value from each other range below 187 (for example 98, 126, 131, 137, 141, 149), to the functional test and both vector files.
