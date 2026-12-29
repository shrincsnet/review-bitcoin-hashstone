# Reproduction — Fix skipped-test crash in test_runner and extend mempool activation test to Taproot 0xc2

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/mempool_hashstone_activation.py`
- `test/functional/test_runner.py`

## Cited source locations

- `test/functional/test_runner.py:453-852` (`TestHandler.get_next: unguarded re.search().group(1) on TEST_EXIT_SKIPPED`) — FND-307311
- `test/functional/mempool_hashstone_activation.py:5-145` (`Module docstring (L10-14) and run_test funding only OP_2 outputs and mining early at H - 3`) — FND-319698
- `src/validation.cpp:1127-1141` (`MemPoolAccept::PolicyScriptChecks pre-activation clearing of SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_TAPS`) — FND-319698
- `src/script/interpreter.cpp:2133-2256` (`ExecuteTapleaf 0xc2 leaf-version check versus VerifyWitnessProgram witness v2 early exit`) — FND-319698
- `test/functional/feature_tapscript_c2.py:480-486` (`Far-inactive hashstone@100000 invalid-signature Taproot 0xc2 testmempoolaccept check`) — FND-319698
- `test/functional/feature_p521_tapscript.py:337-370` (`Far-inactive invalid-signature relay check and block-only test_activation without mempool calls`) — FND-319698

## Suggested fix for FND-307311

Bind the match before accessing `.group(1)`: `match = re.search(r"Test Skipped: (.*)", stdout)` and `skip_reason = match.group(1).strip() if match else ""`.

## Suggested fix for FND-319698

Fund companion witness v1 Taproot `0xc0` and `0xc2` outputs to test `H - 2` versus `H - 1` policy, and admit a valid `-acceptnonstdtxn=1` spend of `utxos[3]` at `H - 2` across an empty block `H - 1` into block `H`.
