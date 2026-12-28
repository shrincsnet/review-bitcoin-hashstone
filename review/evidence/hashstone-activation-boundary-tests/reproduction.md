# Reproduction — Test both Hashstone script flags and mempool rejection at the activation boundary

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p521_tapscript.py`

## Cited source locations

- `src/validation.cpp:2369-2376` — FND-193907
- `src/validation.cpp:1128-1140` — FND-193907
- `src/consensus/params.h:151-168` — FND-193907
- `src/script/interpreter.cpp:2132-2145` — FND-193907
- `src/script/interpreter.cpp:2222-2226` — FND-193907
- `src/kernel/chainparams.cpp:605-605` — FND-193907
- `test/functional/rpc_blockchain.py:213-226` — FND-193907
- `test/functional/rpc_blockchain.py:255-274` — FND-193907
- `test/functional/feature_p521_tapscript.py:351-370` — FND-193907
- `test/functional/feature_p521_tapscript.py:383-392` — FND-193907
- `test/functional/feature_p2mr.py:282-291` — FND-193907
- `test/functional/feature_tapscript_c2.py:480-486` — FND-193907
- `src/test/pq_script_assets_tests.cpp:25-47` — FND-193907
- `src/test/large_stack_item_tests.cpp:32-33` — FND-193907
- `test/functional/feature_p521_tapscript.py:167-181` — FND-192604
- `test/functional/feature_p521_tapscript.py:318-335` — FND-192604
- `test/functional/feature_p521_tapscript.py:337-349` — FND-192604
- `test/functional/feature_p521_tapscript.py:351-370` — FND-192604
- `test/functional/feature_p521_tapscript.py:383-392` — FND-192604
- `src/validation.cpp:1128-1147` — FND-192604
- `src/validation.cpp:2369-2372` — FND-192604
- `src/consensus/params.h:151-168` — FND-192604
- `src/script/interpreter.cpp:2133-2147` — FND-192604
- `src/script/interpreter.cpp:1883-1902` — FND-192604
- `src/script/script_error.cpp:76-77` — FND-192604
- `src/script/script_error.cpp:110-111` — FND-192604
- `src/policy/policy.h:102-131` — FND-192604
- `src/kernel/chainparams.cpp:605-605` — FND-192604
- `test/functional/feature_p2mr.py:282-291` — FND-192604
- `test/functional/feature_tapscript_c2.py:480-486` — FND-192604

## Suggested fix for FND-193907

Add a test that restarts with -testactivationheight=hashstone@H, reads the script flags at H-1 and H through getdeploymentinfo with an explicit block hash, and asserts both names absent at H-1 and both present at H.

## Suggested fix for FND-192604

Add testmempoolaccept at tip H-1 in test_activation for the same garbage spend, assert 'Invalid P-521 signature size', and add the matching assertion at H-2 for 'Taproot version reserved for soft-fork upgrades'.
