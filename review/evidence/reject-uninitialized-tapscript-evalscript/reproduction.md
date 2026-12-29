# Reproduction — Reject tapscript sigversions in the EvalScript overload without ScriptExecutionData

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`
- `src/test/script_tests.cpp`

## Cited source locations

- `src/script/interpreter.cpp:365-397` — FND-324169
- `src/script/interpreter.cpp:1347-1362` — FND-324169
- `src/script/interpreter.cpp:2131-2148` — FND-324169
- `src/script/interpreter.cpp:2264-2355` — FND-324169
- `src/script/interpreter.cpp:1676-1683` — FND-324169
- `src/script/interpreter.h:224-250` — FND-324169
- `src/script/interpreter.h:428-430` — FND-324169
- `src/test/large_stack_item_tests.cpp:70-80` — FND-324169
- `src/script/sign.cpp:821-855` — FND-324169
- `src/psbt.cpp:552-584` — FND-324169
- `src/wallet/feebumper.cpp:218-239` — FND-324169
- `src/policy/policy.cpp:242-249` — FND-324169
- `src/bench/verify_script.cpp:124-131` — FND-324169

## Suggested fix for FND-324169

Reject tapscript sigversions in the overload without ScriptExecutionData by returning a script error, or make that overload require BASE or WITNESS_V0; callers needing tapscript execution must use the overload that takes initialized ScriptExecutionData.
