# Reproduction — Add 0xc2 leaf vectors for large pushes, OP_SUCCESSx, OP_VERIF and 0xc2 stack-element comparisons

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/script/interpreter.cpp:2032-2068` (`ExecuteWitnessScript`) — FND-188581
- `src/script/interpreter.cpp:566-575` (`EvalScriptImpl per-push size check`) — FND-188581
- `src/script/interpreter.cpp:2133-2147` (`ExecuteTapleaf`) — FND-188581
- `src/script/script.cpp:361-419` (`GetScriptOp and IsOpSuccess`) — FND-188581
- `src/script/interpreter.h:209-222` (`SigVersion, IsTapscript, MaxScriptElementSize`) — FND-188581
- `src/script/script.h:33-34` (`MAX_SCRIPT_ELEMENT_SIZE`) — FND-188581
- `src/script/script.h:85-88` (`MAX_TAPSCRIPT_C2_ELEMENT_SIZE`) — FND-188581
- `src/script/script.h:523-531` (`CScript::GetOp overloads`) — FND-188581
- `bip-tapscript-c2.md:105-130` (`Validation steps 2-4 and push-opcode limits`) — FND-188581
- `src/test/data/pq_script_assets.json:1441-1557` (`push_max, push_over, push4, success_wins`) — FND-188581
- `src/test/pq_script_assets_tests.cpp:69-121` (`pq_script_assets vector consumer`) — FND-188581
- `bip-tapscript-c2/test-vectors.json` (`Complete 200-entry vector corpus`) — FND-188581
- `test/functional/feature_tapscript_c2.py:300-323` (`Large-push and OP_SUCCESSx leaf definitions`) — FND-188581
- `test/functional/feature_tapscript_c2.py:452-477` (`Large-push and OP_SUCCESSx test execution`) — FND-188581
- `bip-0363.md:83-90` (`SHRINCS public-key and signature sizes`) — FND-188581
- `src/script/interpreter.cpp:2067-2105` (`ExecuteWitnessScript comparison`) — FND-188581
- `p521/src/modules/schnorrsig/main_impl.h:98-125` (`secp521r1_schnorrsig_verify`) — FND-188581
- `src/script/interpreter.cpp:2034-2050` (`ExecuteWitnessScript tapscript pre-scan: GetOp skip with no condition stack or size test, IsOpSucces`) — FND-199661
- `test/functional/feature_tapscript_c2.py:262-264` (`big (600 bytes), biggest (6,000) and too_big (6,001) byte strings used by the leaves and attempts`) — FND-199661
- `test/functional/feature_tapscript_c2.py:299-322` (`leaf list: success_wins is OP_SUCCESS187 alone, push_over is the 6,001-byte push with OP_DROP OP_1, `) — FND-199661
- `test/functional/feature_tapscript_c2.py:453-467` (`attempts: push_over expects ERR_PUSH_SIZE; success_wins spends the success leaf with a 6,001-byte wi`) — FND-199661
- `test/functional/feature_taproot.py:1189-1221` (`OP_SUCCESSx spender set at leaf version 0xc0: unexecif_success and bigpush_success are separate leav`) — FND-199661
- `src/test/data/pq_script_assets.json:1540-1570` (`entries 73-74 (success_wins, success_d2): 1-byte scripts; the 6,001-byte item of entry 73 is a witne`) — FND-199661
- `test/functional/test_framework/script.py:60-68` (`CScript data encoder: a datum of 256..65535 bytes is encoded as OP_PUSHDATA2`) — FND-199661
- `src/test/large_stack_item_tests.cpp:25-77` (`0xc2 EvalScript unit-test harness: stack items only; no OP_SUCCESS or OP_IF-branch push script anywh`) — FND-199661
- `src/script/interpreter.cpp:584-611` (`EvalScriptImpl disabled-opcode check and fExec/OP_IF..OP_ENDIF dispatch`) — FND-190688
- `src/script/interpreter.cpp:1319-1335` (`default SCRIPT_ERR_BAD_OPCODE`) — FND-190688
- `src/script/interpreter.cpp:2032-2068` (`ExecuteWitnessScript OP_SUCCESSx pre-scan and SharedStackItem conversion`) — FND-190688
- `src/script/script.cpp:413-419` (`IsOpSuccess opcode set excluding 101 and 102`) — FND-190688
- `test/functional/feature_tapscript_c2.py:265-323` (`c2 leaf/script definitions omit OP_VERIF/OP_VERNOTIF`) — FND-190688
- `src/test/large_stack_item_tests.cpp:162-193` (`random_scripts opcode lists omit OP_VERIF/OP_VERNOTIF`) — FND-190688
- `src/script/interpreter.cpp:507-510` (`operator==(const SharedStackItem&, const SharedStackItem&)`) — FND-190063
- `src/script/interpreter.cpp:1010-1035` (`EvalScriptImpl: OP_EQUAL, OP_EQUALVERIFY`) — FND-190063
- `src/test/data/pq_script_assets.json:1-7490` (`all 168 entries; c2/dup comments at 1218 and 1387`) — FND-190063
- `test/functional/feature_tapscript_c2.py:281-302` (`leaves for large elements (hash, size, dup, push_max)`) — FND-190063
- `src/test/large_stack_item_tests.cpp:96-206` (`Compare, repeated_hashes, truth_values, random_scripts`) — FND-190063
- `bip-tapscript-c2.md:139-140` (`OP_EQUAL and OP_EQUALVERIFY on elements of up to 6,000 bytes`) — FND-190063
- `bip-tapscript-c2.md:257-278` (`Implementation assumption`) — FND-190063
- `bip-tapscript-c2/test-vectors.json:163-201` (`c2/equal (163-166), c2/equalverify (167-168), p2mr/equal (201)`) — FND-190063
- `src/script/interpreter.cpp:465-474` (`SharedStackItem class comment`) — FND-190063
- `bip-tapscript-c2.md:401-417` (`What is not kept; what later proposals must preserve`) — FND-190063
- `src/policy/policy.h:38-62` (`MAX_STANDARD_TX_WEIGHT, MAX_STANDARD_TAPSCRIPT_C2_STACK_ITEM_SIZE`) — FND-190063

## Suggested fix for FND-188581

Add Taproot and P2MR cases with `OP_PUSHDATA2` and `OP_PUSHDATA4` payloads at 521, 5,778, and 6,000 bytes followed by `OP_SUCCESS80`, and assert consensus success. Keep the existing 6,001-byte no-success rejection as the control.

## Suggested fix for FND-199661

Add one spend of such a leaf to the functional test for the new leaf version, expecting success, and the same spend under the discouraging policy flag, expecting refusal. A matching entry in the shared script-test data would pin the case for other implementations.

## Suggested fix for FND-190688

Add 0xc2 cases in the functional test and vector files that place OP_VERIF and OP_VERNOTIF after OP_FALSE OP_IF, expect the bad-opcode script error, and execute the shared-pointer stack.

## Suggested fix for FND-190063

Add the BIP's seven spends to pq_script_assets.json, and matching leaves to feature_tapscript_c2.py.
