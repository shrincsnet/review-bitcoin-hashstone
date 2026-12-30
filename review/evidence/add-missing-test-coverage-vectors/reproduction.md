# Reproduction — Add missing test vectors for tapscript budget, sigcache entry and P2MR annex ordering

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`
- `test/functional/feature_p2mr.py`

## Cited source locations

- `bip-tapscript-c2/test-vectors.json:135-141` — FND-343274
- `bip-tapscript-c2/test-vectors.json:192-198` — FND-343274
- `bip-tapscript-c2.md:190-201` — FND-343274
- `bip-tapscript-c2.md:491-520` — FND-343274
- `src/script/interpreter.cpp:368-396` — FND-343274
- `src/script/interpreter.cpp:1196-1215` — FND-343274
- `src/script/miniscript.h:253-256` — FND-343274
- `test/functional/feature_taproot.py:992-995` (`leaves t14 and t15, the pair in one leaf at leaf version 0xc0`) — FND-343274
- `test/functional/feature_taproot.py:1104-1109` (`SIGOPS_RATIO_SCRIPTS 1 to 3, a charged OP_CHECKSIGADD at the boundary at leaf version 0xc0`) — FND-343274
- `test/functional/feature_tapscript_c2.py:266-280` — FND-343274
- `src/script/sigcache.h:42-43` — FND-338450
- `src/script/sigcache.cpp:54-58` — FND-338450
- `src/script/sigcache.cpp:123-131` — FND-338450
- `src/test/p521_tests.cpp:120-159` — FND-338450
- `src/test/shrincs_tests.cpp:134-189` — FND-338450
- `src/test/pq_script_assets_tests.cpp:49-63` — FND-338450
- `src/test/transaction_tests.cpp:544-549` — FND-338450
- `src/test/script_tests.cpp:140-150` — FND-338450
- `src/test/data/pq_script_assets.json:6442-6523` (`entries 117-120, the p2mr/short group (117 no elements, 118 one element, 119 two with a trailing ann`) — FND-352117
- `src/script/interpreter.cpp:2225-2237` (`VerifyWitnessProgram P2MR arm: empty-witness, fewer-than-two and annex tests`) — FND-352117
- `test/functional/feature_p2mr.py:244-254` (`short-witness table that generates entries 117-120`) — FND-352117
- `src/test/pq_script_assets_tests.cpp:95-110` (`replay compares the verdict and ScriptErrorString with each entry`) — FND-352117
- `src/script/script_error.cpp:89-91` (`the two error strings the orders report`) — FND-352117
- `src/script/script.h:64` (`ANNEX_TAG = 0x50`) — FND-352117

## Suggested fix for FND-343274

Four rows. The two opcodes in one leaf. Three verifies and a final add with a 37-byte annex, so the
add brings the budget to exactly 0. The same with 36 bytes, so it reaches -1 and must fail. An add
alone there, as the control. Unknown key types make them buildable with no private key.

## Suggested fix for FND-338450

Add a unit test beside the P-521 cache test that computes ComputeEntrySchnorr for one key, sighash and signature, changes each independently, and requires every entry to differ and a lookup to miss; also store a valid entry and require a changed input to miss.

## Suggested fix for FND-352117

Add one tuple to the short-witness table of test/functional/feature_p2mr.py, lines 246-249: a witness holding the single one-byte element 0x50, expecting "Witness program hash mismatch".
