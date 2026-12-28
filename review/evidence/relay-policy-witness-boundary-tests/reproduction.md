# Reproduction — Add relay-policy boundary tests for witness item caps on P2MR and Taproot

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/policy/policy.cpp:328-353` (`IsWitnessStandard`) — FND-186596
- `test/functional/feature_p2mr.py:227-325` (`P2MRTest.run_test and shrincs_keys`) — FND-186596
- `test/functional/feature_tapscript_c2.py:363-371` (`TapscriptC2Test relay checks`) — FND-186596
- `src/policy/policy.h:59-62` (`MAX_STANDARD_TAPSCRIPT_C2_STACK_ITEM_SIZE`) — FND-186596
- `src/policy/policy.cpp:341-354` (`IsWitnessStandard, 0xc2 item limit loop, script and control block skipped`) — FND-187248
- `src/policy/policy.h:56-62` (`MAX_STANDARD_TAPSCRIPT_C2_STACK_ITEM_SIZE (5778)`) — FND-187248
- `test/functional/feature_tapscript_c2.py:216-236` (`relay() helper: testmempoolaccept with allowed or expected reason`) — FND-187248
- `test/functional/feature_tapscript_c2.py:192-199` (`attempt() helper: block submission, relay check only when refusal expected`) — FND-187248
- `test/functional/feature_tapscript_c2.py:300-322` (`push_max, push_only and push4 leaf definitions`) — FND-187248
- `test/functional/feature_tapscript_c2.py:449-460` (`large-element tests: push_max and push4 through submitblock, push4 relay refusal`) — FND-187248
- `test/functional/feature_p2mr.py:319-347` (`relay-accepted 0xc2 Merkle-root spends (stateless and P-521 signatures)`) — FND-187248
- `test/functional/feature_p521_tapscript.py:316-347` (`relay-accepted P-521 signature spends of 0xc2 leaves`) — FND-187248
- `src/validation.cpp:893-894` (`IsWitnessStandard refusal inside PreChecks, before PolicyScriptChecks`) — FND-187248
- `src/test/script_standard_tests.cpp:1-513` (`whole file: no witness-standardness coverage`) — FND-187248
- `src/test/transaction_tests.cpp:1-1157` (`whole file: no witness-standardness coverage`) — FND-187248
- `test/functional/p2p_segwit.py:1807-1819` (`legacy P2WSH witness limits: 100-element stack, 80-byte item`) — FND-187248
- `src/script/script.h:84-89` (`MAX_TAPSCRIPT_C2_ELEMENT_SIZE (6000)`) — FND-187248
- `src/script/interpreter.cpp:2030-2067` (`ExecuteWitnessScript: element limit applied after script and control block are popped`) — FND-187248
- `src/policy/policy.cpp:324-358` (`IsWitnessStandard Taproot and P2MR stack item limits`) — FND-190648
- `src/policy/policy.h:56-62` (`MAX_STANDARD_TAPSCRIPT_STACK_ITEM_SIZE 80 and c2 5778`) — FND-190648
- `test/functional/feature_p2mr.py:256-291` (`P2MR relay checks: 64-byte accept and 81-byte reject`) — FND-190648
- `test/functional/feature_p2mr.py:316-348` (`P2MR c2 relay checks`) — FND-190648
- `test/functional/feature_tapscript_c2.py:363-371` (`Taproot-only 80/81-byte c0 relay checks`) — FND-190648
- `src/policy/policy.cpp:268-365` — FND-192588
- `src/validation.cpp:885-895` — FND-192588
- `src/validation.cpp:1121-1136` — FND-192588
- `src/validation.cpp:1370-1381` — FND-192588
- `test/functional/feature_p2mr.py:256-292` — FND-192588
- `test/functional/feature_tapscript_c2.py:363-371` — FND-192588
- `test/functional/feature_tapscript_c2.py:480-485` — FND-192588
- `test/functional/feature_p521_tapscript.py:337-349` — FND-192588
- `bip-tapscript-c2.md:455-468` — FND-192588
- `src/policy/policy.cpp:268-365` — FND-204980
- `src/script/interpreter.cpp:2222-2237` — FND-204980
- `src/policy/policy.h:163-170` — FND-204980
- `test/functional/feature_p2mr.py:244-280` — FND-204980
- `test/functional/feature_taproot.py:337-350` — FND-204980
- `test/functional/feature_taproot.py:743-753` — FND-204980
- `test/functional/feature_p521_tapscript.py:304-315` — FND-204980
- `test/functional/feature_tapscript_c2.py:216-226` — FND-204980
- `src/test/data/pq_script_assets.json:6458-6496` — FND-204980
- `src/test/pq_script_assets_tests.cpp:49-62` — FND-204980
- `src/test/fuzz/script_interpreter.cpp:19-48` — FND-204980
- `src/test/large_stack_item_tests.cpp:50-67` — FND-204980
- `src/test/script_standard_tests.cpp:125-128` — FND-204980
- `src/test/transaction_tests.cpp:1109-1113` — FND-204980
- `bip-0360.mediawiki:224-227` — FND-204980
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1500-1525` — FND-204980
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-204980

## Suggested fix for FND-186596

Add relay checks of 5,778 bytes (accepted) and 5,779 bytes (refused) on the new output type, as the attached test does, and either add the new output type to the leaf-version test or correct its opening description.

## Suggested fix for FND-187248

Spend the big-push leaves through the memory pool expecting acceptance, and keep the 5,779-byte item refusal beside them. The relay helper already supports this.

## Suggested fix for FND-190648

Add a relay check that spends a P2MR 0xc0 leaf with an 80-byte initial stack item and expects acceptance, beside the existing 81-byte rejection, so a P2MR-specific cap below 80 fails the suite.

## Suggested fix for FND-192588

Add a testmempoolaccept check below the activation height that spends a witness version 2 output with a leaf-version-0xc2 stack item of 5,779 bytes and expects bad-witness-nonstandard, beside the existing within-limits reserved-version check.

## Suggested fix for FND-204980

Add a relay check of a one-element P2MR witness expecting the script error, and of a Taproot key path spend whose signature begins with 0x50 accepted as standard. A unit test can call the policy function with both stacks.
