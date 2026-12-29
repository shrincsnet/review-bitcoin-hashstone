# Reproduction — Harden 0xc2 test vectors: stack order, SIGHASH_SINGLE key mix, and entry 35 description

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/large_stack_item_tests.cpp`

## Cited source locations

- `bip-tapscript-c2/test-vectors.json:53-58` — FND-317057
- `src/test/data/pq_script_assets.json:1086-1210` — FND-317057
- `bip-tapscript-c2.md:97-145` — FND-317057
- `bip-tapscript-c2.md:491-514` — FND-317057
- `src/script/interpreter.cpp:866-983` — FND-317057
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-317057
- `src/script/interpreter.cpp:2018-2067` — FND-317057
- `src/test/large_stack_item_tests.cpp:96-206` — FND-317057
- `src/script/interpreter.cpp:857-974` — FND-317057
- `bip-tapscript-c2.md:154-159` — FND-328314
- `bip-tapscript-c2.md:214-240` — FND-328314
- `bip-tapscript-c2.md:419-423` — FND-328314
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-328314
- `test/functional/feature_p2mr.py:151-158` — FND-328314
- `test/functional/feature_p2mr.py:294-369` — FND-328314
- `test/functional/feature_tapscript_c2.py:266-267` — FND-328314
- `test/functional/feature_tapscript_c2.py:339-358` — FND-328314
- `test/functional/feature_p521_tapscript.py:120` — FND-328314
- `test/functional/feature_p521_tapscript.py:227-255` — FND-328314
- `src/test/data/pq_script_assets.json:1-7490` — FND-328314
- `src/script/interpreter.cpp:1666-1684` — FND-328314
- `src/script/interpreter.cpp:1886-1925` — FND-328314
- `src/script/interpreter.cpp:2150-2164` — FND-328314
- `src/script/interpreter.cpp:2222-2252` — FND-328314
- `src/script/interpreter.h:344` — FND-328314
- `bip-tapscript-c2/test-vectors.json:16-38` (`c2/single entries 14, 35 and 36`) — FND-326324
- `src/test/data/pq_script_assets.json:731-772` (`Stateful and stateless indicator entries`) — FND-326324
- `src/test/data/pq_script_assets.json:289-309` (`Altered byte control`) — FND-326324
- `bip-tapscript-c2.md:188-222` (`Signature check steps 1-8`) — FND-326324
- `src/script/interpreter.cpp:378-407` (`EvalChecksigTapscript`) — FND-326324
- `src/script/interpreter.cpp:1905-1927` (`CheckShrincsSignature`) — FND-326324
- `src/test/pq_script_assets_tests.cpp:75-104` (`pq_script_assets`) — FND-326324
- `leaf-version-0xc2.mediawiki:67-77` (`OP_CHECKSIG`) — FND-326324
- `bip-0363/impl/shrincs.py:1928-1942` (`shrincs_verify`) — FND-326324
- `impl/shrincs.py:1927-1941` (`shrincs_verify`) — FND-326324
- `include/shrincs.h:19-79` (`WOTS+C public interface`) — FND-326324
- `src/script/interpreter.cpp:395-411` (`GetP2MRKeyType`) — FND-326324
- `src/test/p2mr_tests.cpp:61-74` (`script_vectors`) — FND-326324
- `src/script/script.h:81-83` (`SHRINCS indicator and validation weights`) — FND-326324
- `src/script/script_error.cpp:104-121` (`ScriptErrorString`) — FND-326324

## Suggested fix for FND-317057

Add a second version of each spend with the first element set to 600 zero bytes. The correct result remains 01. Skipping the move now leaves a false element and fails the spend.

## Suggested fix for FND-328314

Add a P2MR 0xc2 leaf with 32-, 48- and 66-byte keys checked under SIGHASH_SINGLE over the same output, plus a functional test or shared vector where each signature uses its own key_version. The case should pass; a verifier reusing the first message or key_version would fail.

## Suggested fix for FND-326324

Describe entry 35 in both files as charged 160 and rejected for invalid signature size. Keep the witness and expected error unchanged.
