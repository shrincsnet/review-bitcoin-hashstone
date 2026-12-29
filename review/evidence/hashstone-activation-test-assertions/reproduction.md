# Reproduction — Tighten hashstone activation tests and add a submitpackage activation test

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/mempool_hashstone_activation.py`

## Cited source locations

- `test/functional/mempool_hashstone_activation.py:5-145` (`MempoolHashstoneActivationTest.run_test, restart, accept`) — FND-299528
- `src/validation.cpp:1128-1143` (`MemPoolAccept::PolicyScriptChecks`) — FND-299528
- `test/functional/feature_p2mr.py:188-622` (`P2MRTest.mine and test_tripwire`) — FND-299528
- `test/functional/mempool_hashstone_activation.py:112-117` (`early c2_true send, mining, empty-mempool and height assertions`) — FND-306087
- `test/functional/mempool_hashstone_activation.py:119-145` (`later UTXO checks and block-H txid membership control`) — FND-306087
- `src/validation.cpp:1121-1150` — FND-273611
- `src/validation.cpp:1314-1427` — FND-273611
- `src/validation.cpp:1438-1561` — FND-273611
- `src/validation.cpp:1593-1617` — FND-273611
- `src/validation.cpp:1619-1720` — FND-273611
- `src/validation.cpp:1806-1835` — FND-273611
- `src/rpc/mempool.cpp:395-400` — FND-273611
- `src/rpc/mempool.cpp:1457-1467` — FND-273611
- `src/net_processing.cpp:4751-4794` — FND-273611
- `test/functional/feature_p2mr.py:269-291` — FND-273611
- `test/functional/feature_p521_tapscript.py:318-370` — FND-273611
- `test/functional/feature_tapscript_c2.py:216-226` — FND-273611
- `test/functional/feature_tapscript_c2.py:480-486` — FND-273611

## Suggested fix for FND-299528

Immediately after line 129, repeat the line 123 call with the same output and c2_true. Assert that it is allowed. Keep the restart checks for both policy settings.

## Suggested fix for FND-306087

Save the txid returned by `sendrawtransaction` and the hash returned by `generate`. Fetch that block and assert both its H - 3 height and membership of the early txid, using the existing block-H check as the pattern.

## Suggested fix for FND-273611

Add a submitpackage test with a child-with-parents package containing a P2MR spend and a leaf-version-0xc2 spend, first at a tip before activation and at the activation boundary, asserting the pre-activation rejection, then after activation asserting acceptance.
