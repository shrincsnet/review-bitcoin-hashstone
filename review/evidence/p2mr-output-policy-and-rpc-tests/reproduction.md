# Reproduction — Add output-side tests for P2MR in IsStandardTx and RPC decoding

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/script_standard_tests.cpp`
- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/policy/policy.cpp:81-175` (`IsStandard and IsStandardTx: output loop, scriptpubkey rejection, datacarrier and dust handling`) — FND-193038
- `src/script/solver.cpp:156-185` (`Solver witness branch: WITNESS_V2_P2MR at version 2 and 32 bytes, WITNESS_UNKNOWN for other in-forma`) — FND-193038
- `src/test/script_standard_tests.cpp:125-140` (`Solver-only P2MR coverage: OP_2 32-byte WITNESS_V2_P2MR, OP_2 33-byte WITNESS_UNKNOWN`) — FND-193038
- `src/test/transaction_tests.cpp:1109-1130` (`spends_witness_prog: Solver split for versions 2 to 16 plus SpendsNonAnchorWitnessProg, no IsStandar`) — FND-193038
- `test/functional/feature_p2mr.py:256-290` (`functional relay checks for P2MR spends via testmempoolaccept (input side)`) — FND-193038
- `src/rpc/rawtransaction.cpp:1487-1612` — FND-191803
- `test/functional/feature_p2mr.py:1-373` — FND-191803
- `src/kernel/chainparams.cpp:111-682` — FND-191803
- `src/key_io.cpp:70-80` — FND-191803
- `src/rpc/rawtransaction.cpp:398-430` (`createrawtransaction calls ConstructTransaction and returns raw transaction hex`) — FND-192602
- `test/functional/feature_p2mr.py:138-170` (`P2MR funding supplies tree.spk directly to MiniWallet; no address-to-script RPC`) — FND-192602
- `test/functional/feature_p2mr.py:256-259` (`decodescript assertion checks witness_v2_p2mr type only`) — FND-192602
- `src/test/script_standard_tests.cpp:304-318` (`32-byte v2 destination extraction and Bech32m prefix check without an RPC call`) — FND-192602
- `src/rpc/rawtransaction.cpp:85-95` — FND-197584
- `src/rpc/rawtransaction.cpp:367-393` — FND-197584
- `src/rpc/rawtransaction.cpp:507-517` — FND-197584
- `src/rpc/blockchain.cpp:265-280` — FND-197584
- `src/addresstype.cpp:93-98` — FND-197584
- `src/key_io.cpp:70-80` — FND-197584
- `src/script/solver.cpp:29-33` — FND-197584
- `src/script/solver.cpp:169-173` — FND-197584
- `test/functional/feature_p2mr.py:255-259` — FND-197584
- `test/functional/rpc_blockchain.py:676-684` — FND-197584
- `test/functional/rpc_blockchain.py:715-720` — FND-197584
- `src/test/script_standard_tests.cpp:304-318` — FND-197584
- `src/test/transaction_tests.cpp:1109-1116` — FND-197584
- `src/test/pq_script_assets_tests.cpp:75-99` — FND-197584
- `test/functional/test_framework/script_assets.py:31-47` — FND-197584

## Suggested fix for FND-193038

Add direct IsStandardTx cases beside the existing Solver cases: a transaction output of OP_2 with a 32-byte program (expect standard), OP_2 with a 33-byte program (expect standard, as WITNESS_UNKNOWN), and OP_2 with a program outside the 2-to-40-byte witness format (expect rejection, reason scriptpubkey). No new harness is needed.

## Suggested fix for FND-191803

Decode a PSBT version 2 fixture with one such output and one leaf. Compare the full expected address and numeric leaf version at the same output index. Use a regtest address in the functional test and mainnet parameters for a literal `bc1z` case.

## Suggested fix for FND-192602

Add one `createrawtransaction` and one `sendtoaddress` functional case using the same written-out regtest Bech32m v2 address with a 32-byte program. Decode each resulting transaction and assert the script is `OP_2` followed by that program.

## Suggested fix for FND-197584

Add a functional case that mines a block spending a version-2, 32-byte witness program, requests the transaction with verbosity 2 or the block with verbosity 3, and compares the prevout scriptPubKey type and full address against written-out expected strings, using distinct program bytes so an encoding or ordering change is visible.
