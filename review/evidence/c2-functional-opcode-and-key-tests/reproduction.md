# Reproduction — Extend 0xc2 functional tests for CHECKMULTISIGVERIFY, MINIMALIF and SEC1 P-521 keys

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p521_tapscript.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:125-145` (`Script execution: BIP342 inheritance and OP_IF/OP_NOTIF operand rule`) — FND-186986
- `test/functional/feature_tapscript_c2.py:100-106` (`ERR_SIG_SIZE through ERR_MINIMALIF; ERR_MULTISIG at L105 and ERR_MINIMALIF at L106`) — FND-186986
- `test/functional/feature_tapscript_c2.py:44-87` (`test_framework.script imports; OP_CHECKMULTISIG at L58 and OP_IF at L69, no OP_CHECKMULTISIGVERIFY o`) — FND-186986
- `test/functional/feature_tapscript_c2.py:306-310` (`leaves multisig (OP_CHECKMULTISIG) at L308 and minimalif (OP_IF) at L309`) — FND-186986
- `test/functional/feature_tapscript_c2.py:463-468` (`attempts for multisig (L466) and minimalif with [b"\x02"] (L467)`) — FND-186986
- `src/script/interpreter.cpp:730-747` (`OP_IF/OP_NOTIF tapscript minimal-argument rule; SCRIPT_ERR_TAPSCRIPT_MINIMALIF at L745`) — FND-186986
- `src/script/interpreter.cpp:1217-1220` (`OP_CHECKMULTISIG/OP_CHECKMULTISIGVERIFY disabled under IsTapscript; SCRIPT_ERR_TAPSCRIPT_CHECKMULTIS`) — FND-186986
- `src/script/interpreter.h:212-222` (`SigVersion::TAPSCRIPT_C2 and IsTapscript(SigVersion)`) — FND-186986
- `src/script/script_error.cpp:122-125` (`SCRIPT_ERR_TAPSCRIPT_CHECKMULTISIG and SCRIPT_ERR_TAPSCRIPT_MINIMALIF strings`) — FND-186986
- `src/test/data/pq_script_assets.json:1584-1616` (`0-based entries 75 c2/multisig and 76 c2/minimalif`) — FND-186986
- `src/test/large_stack_item_tests.cpp:162-206` (`random_scripts: OTHER_OPS L169-172, SIZES L173, aggregate assertions L203-205`) — FND-186986
- `bip-tapscript-c2.md:152-170` — FND-187816
- `bip-tapscript-c2.md:188-202` — FND-187816
- `bip-tapscript-c2/test-vectors.json:149-151` — FND-187816
- `bip-tapscript-c2/test-vectors.json:200-200` — FND-187816
- `test/functional/feature_p521_tapscript.py:5-11` — FND-187816
- `test/functional/feature_p521_tapscript.py:82-146` — FND-187816
- `test/functional/feature_p521_tapscript.py:216-286` — FND-187816
- `test/functional/feature_p521_tapscript.py:318-349` — FND-187816
- `test/functional/feature_tapscript_c2.py:240-280` — FND-187816
- `test/functional/feature_tapscript_c2.py:384-391` — FND-187816
- `src/test/data/pq_script_assets.json:1-7490` — FND-187816
- `src/policy/policy.h:118-131` — FND-187816
- `test/functional/test_framework/script_assets.py:16-17` — FND-187816
- `test/functional/test_framework/p521.py:23-23` — FND-187816
- `test/functional/test_framework/p521.py:61-62` — FND-187816

## Suggested fix for FND-186986

Add spends to feature_tapscript_c2.py that run OP_CHECKMULTISIGVERIFY expecting ERR_MULTISIG, and OP_IF and OP_NOTIF with 521-byte and 6,000-byte non-minimal arguments expecting ERR_MINIMALIF.

## Suggested fix for FND-187816

Add block and mempool cases to feature_p521_tapscript.py for 67-byte compressed and 133-byte uncompressed SEC1 keys in a 0xc2 leaf: accepted with non-empty signature, false with empty signature, and rejected under standard relay flags. Regenerate the shared script fixture to cover the four specification rows in the unit test.
