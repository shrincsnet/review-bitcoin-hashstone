# Reproduction — Add 0xc2 vectors and a test for budget ordering, witness-count size, large keys and numeric limits

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/script/interpreter.cpp:368-423` (`EvalChecksigTapscript: the charge and its negative test (L381-396) before the verifier calls (L400-4`) — FND-335528
- `src/script/interpreter.cpp:2133-2148` (`ExecuteTapleaf: the budget starts at the serialized witness size plus VALIDATION_WEIGHT_OFFSET`) — FND-335528
- `src/script/script.h:67-91` (`the charges 50, 201, 160 and 750, and the offset 50, with the note that they are set from verifier b`) — FND-335528
- `src/script/interpreter.h:304-319` (`the verifier methods, which receive the ScriptExecutionData holding the budget`) — FND-335528
- `test/functional/feature_tapscript_c2.py:400-402` (`the stateless-indicator attempt that catches a SHRINCS verify-first change but not an after-call one`) — FND-335528
- `test/functional/feature_p521_tapscript.py:296-309` (`the P-521 attempts that end in the weight error, each with a valid signature`) — FND-335528
- `src/test/large_stack_item_tests.cpp:35-79` (`the mock checker and the P2MR spend of one 0xc2 leaf that the added tests follow`) — FND-335528
- `src/test/data/pq_script_assets.json:1-7490` — FND-331693
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-331693
- `src/script/interpreter.cpp:2133-2147` — FND-331693
- `src/script/script.h:603-608` — FND-331693
- `bip-tapscript-c2.md:247-253` — FND-331693
- `src/test/script_tests.cpp:1749-1792` — FND-331693
- `src/test/script_tests.cpp:1827-1855` — FND-331693
- `src/test/data/pq_script_assets.json:540-640` (`168 shared vectors; unknown-key rows 26-29 push 49-byte keys`) — FND-335808
- `src/script/interpreter.cpp:368-431` (`EvalChecksigTapscript upgradable-pubkey else branch`) — FND-335808
- `src/test/data/pq_script_assets.json:1-7490` (`All 168 shared PQ script asset test vectors`) — FND-331659
- `src/script/script.h:85-88` (`MAX_TAPSCRIPT_C2_ELEMENT_SIZE = 6000`) — FND-331659
- `src/script/script.h:270-277` (`CScriptNum nDefaultMaxNumSize = 4 overflow check`) — FND-331659
- `src/script/interpreter.cpp:1046-1114` (`OP_NOT, OP_0NOTEQUAL, OP_ADD, and OP_NUMEQUAL decoding via CScriptNum`) — FND-331659

## Suggested fix for FND-335528

A test whose checker records the budget it is called with and fails if called after the budget ran
out. Such a test passes on the pinned code and catches all four swapped orders tried.

## Suggested fix for FND-331693

Add a succeeding executed leaf-0xc0 or leaf-0xc2 row with at least 253 witness elements and a charge leaving zero to two units, so omitting two bytes changes the outcome, plus a failing row just below that boundary.

## Suggested fix for FND-335808

Add a shared vector whose unknown-type key is above 520 bytes (for
example 521 and 6000 bytes) in the new leaf version, expecting success
with a non-empty signature.

## Suggested fix for FND-331659

Add leaf-version 0xc2 failure vectors to `src/test/data/pq_script_assets.json` that pass a 600-byte (or 6,000-byte) stack element into `OP_NOT`, `OP_0NOTEQUAL`, `OP_ADD`, and `OP_NUMEQUAL`, expecting script failure from the 4-byte `CScriptNum` overflow check.
