# Reproduction — Add 0xc2 vectors for false final items, annex hashing, NUMEQUAL and empty-key CHECKSIGADD

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` — FND-366625
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-366625
- `bip-tapscript-c2.md:114-142` — FND-366625
- `src/script/interpreter.cpp:53-2148` (`CastToBool, SharedStackItem, EvalScriptImpl, RunWitnessScript, ExecuteTapleaf`) — FND-366625
- `src/script/script.h:34-371` — FND-366625
- `src/test/large_stack_item_tests.cpp:50-160` — FND-366625
- `src/test/pq_script_assets_tests.cpp:75-102` — FND-366625
- `src/script/script_error.cpp:16-17` — FND-366625
- `src/script/interpreter.cpp:48-2283` (`CastToBool and P2MR_PQC witness execution`) — FND-366625
- `src/test/p2mr_tests.cpp:61-84` — FND-366625
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-366625
- `src/test/data/pq_script_assets.json:1-7490` (`Shared P2MR and tapleaf 0xc2 spend test vectors; the eight annex rows are array positions 94, 95, 96`) — FND-369184
- `src/script/interpreter.cpp:2227-2233` (`P2MR path: last witness element starting with ANNEX_TAG is popped as the annex and m_annex_hash is t`) — FND-369184
- `src/script/interpreter.cpp:1651-1664` (`Signature hash: spend_type carries the annex bit and m_annex_hash is written into the hash when an a`) — FND-369184
- `src/script/interpreter.cpp:2136-2144` (`ExecuteTapleaf: an unknown leaf version returns success without executing the script or checking a s`) — FND-369184
- `src/test/pq_script_assets_tests.cpp:69-110` (`Boost harness replaying each row of pq_script_assets.json through VerifyScript under the row's flags`) — FND-369184
- `src/test/data/pq_script_assets.json:1-7490` — FND-369673
- `src/script/interpreter.cpp:1072-1101` — FND-369673
- `src/test/data/pq_script_assets.json:634-675` — FND-369686
- `src/script/interpreter.cpp:368-399` — FND-369686
- `src/script/interpreter.cpp:1196-1213` — FND-369686
- `test/functional/feature_tapscript_c2.py:276-281` — FND-369686
- `src/test/data/pq_script_assets.json:977-997` (`row 46 c2/hybrid (P2TR 0xc2, PUSH32 CHECKSIGVERIFY PUSH48 CHECKSIG)`) — FND-371160
- `src/test/data/pq_script_assets.json:3144-3165` (`row 103 p2mr/shrincs2 (P2MR 0xc2, PUSH48 CHECKSIG PUSH32 CHECKSIGADD OP_2 NUMEQUAL)`) — FND-371160
- `src/test/data/pq_script_assets.json:912-976` (`rows 43-45 c2/add2 (P2TR 0xc2, two 48-byte SHRINCS keys under CHECKSIG/CHECKSIGADD)`) — FND-371160
- `test/functional/feature_tapscript_c2.py:265-274` (`Taproot c2 leaf list: add2 uses a.pk and b.pk; hybrid uses xpk VERIFY and a.pk CHECKSIG`) — FND-371160
- `test/functional/feature_p2mr.py:294-315` (`P2MR shrincs2 definition and case: 48-byte sh_pk CHECKSIG, 32-byte pk CHECKSIGADD, OP_2 NUMEQUAL`) — FND-371160
- `src/test/pq_script_assets_tests.cpp:75-122` (`replay harness checking all 168 rows, errors and flag subsets/supersets`) — FND-371160

## Suggested fix for FND-366625

Add versions of the draft's negative-zero spend with one byte and 520 bytes to both files. Include a true result of the same length for comparison.

## Suggested fix for FND-369184

Change the annex in one already signed row to carry a nonzero payload byte and re-sign that spend over the full annex, keeping its paired row signed as if there were no annex, so the pair then separates a full-content hash from a marker-and-length hash.

## Suggested fix for FND-369673

Add a 0xc2 row whose witness supplies 01 and 0100 to OP_NUMEQUAL and expects success, a twin with 01 and 02 expecting failure, and the same pair under the minimal-data flag expecting a rejection of the padded form.

## Suggested fix for FND-369686

Add two rows to the generating test, mirroring the two empty_key rows but with a leaf that pushes a number, then an empty key, then OP_CHECKSIGADD: one with an empty signature and one with a signature. Both should expect the empty-key error.

## Suggested fix for FND-371160

Add a P2TR 0xc2 leaf `<32-byte xpk> OP_CHECKSIG <48-byte a.pk> OP_CHECKSIGADD OP_2 OP_NUMEQUAL` (and reverse order/empty-signature cases) to `feature_tapscript_c2.py`, regenerate `pq_script_assets.json`, and replay it in `pq_script_assets_tests.cpp`.
