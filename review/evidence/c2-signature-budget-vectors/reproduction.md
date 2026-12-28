# Reproduction — Add 0xc2 vectors for signature reuse, budget boundaries and hash-type sizes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:190-201` (`Signature check steps 1-3, charge per check`) — FND-192550
- `bip-tapscript-c2.md:247-255` (`Resource limits table; nothing but a signature check is charged`) — FND-192550
- `bip-tapscript-c2.md:257-275` (`Implementation assumption: shared copies above 520 bytes`) — FND-192550
- `bip-tapscript-c2/test-vectors.json:39-42` (`c2/mix_stateful and c2/mix_stateless rows`) — FND-192550
- `bip-tapscript-c2/test-vectors.json:134-139` (`p521/tapscript one signature checked 3 and 4 times, budgets 0 and -1`) — FND-192550
- `bip-tapscript-c2/test-vectors.json:1-202` (`Whole-file census of signature checks`) — FND-192550
- `bip-tapscript-c2.md:509-514` (`Vector groups list`) — FND-192550
- `src/script/script.h:74-83` (`SHRINCS weights; copied-signature comment`) — FND-192550
- `src/script/interpreter.cpp:368-397` (`EvalChecksigTapscript charge per call`) — FND-192550
- `src/script/interpreter.cpp:466-525` (`SharedStackItem memo: truth value and hashes only`) — FND-192550
- `src/script/interpreter.cpp:828-838` (`OP_2DUP`) — FND-192550
- `src/script/interpreter.cpp:1171-1193` (`OP_CHECKSIG and OP_CHECKSIGVERIFY`) — FND-192550
- `test/functional/feature_tapscript_c2.py:248-261` (`drain, mix_stateful, mix_stateless`) — FND-192550
- `test/functional/feature_tapscript_c2.py:265-323` (`Leaf list`) — FND-192550
- `test/functional/feature_tapscript_c2.py:404-423` (`pads and the exact-budget mix spends`) — FND-192550
- `test/functional/feature_p521_tapscript.py:127-148` (`P-521 reuse and padded exact-budget leaves`) — FND-192550
- `test/functional/feature_p521_tapscript.py:296-299` (`P-521 reuse and exact-budget attempts`) — FND-192550
- `test/functional/feature_p2mr.py:337` (`P2MR reuse leaf, P-521 key`) — FND-192550
- `src/test/data/pq_script_assets.json:773-870` (`c2/mix rows in the Core asset file`) — FND-192550
- `src/test/data/pq_script_assets.json:1-7490` (`Whole-file census of signature checks`) — FND-192550
- `src/test/large_stack_item_tests.cpp:162-206` (`random_scripts differential test`) — FND-192550
- `bip-tapscript-c2.md:188-201` — FND-194798
- `bip-tapscript-c2.md:251-252` — FND-194798
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-194798
- `src/script/interpreter.cpp:378-397` — FND-194798
- `src/script/interpreter.cpp:2145` — FND-194798
- `src/test/data/pq_script_assets.json:1-7490` — FND-194798
- `test/functional/feature_tapscript_c2.py:248-261` — FND-194798
- `test/functional/feature_tapscript_c2.py:404-423` — FND-194798
- `test/functional/feature_p521_tapscript.py:112-148` — FND-194798
- `test/functional/feature_p521_tapscript.py:292-303` — FND-194798
- `test/functional/feature_p2mr.py:304-369` — FND-194798
- `test/functional/feature_taproot.py:1096-1154` — FND-194798
- `bip-tapscript-c2.md:203-213` — FND-194428
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-194428
- `src/test/data/pq_script_assets.json:1-7490` — FND-194428
- `src/script/interpreter.cpp:1906-1928` — FND-194428
- `src/crypto/shrincs.cpp:335-341` — FND-194428
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-194428
- `bip-tapscript-c2.md:154-159` — FND-194715
- `bip-tapscript-c2.md:203-215` — FND-194715
- `bip-tapscript-c2.md:225-238` — FND-194715
- `bip-tapscript-c2.md:507-518` — FND-194715
- `bip-tapscript-c2/test-vectors.json:34-35` — FND-194715
- `bip-tapscript-c2/test-vectors.json:48` — FND-194715
- `bip-tapscript-c2/test-vectors.json:91` — FND-194715
- `bip-tapscript-c2/test-vectors.json:97` — FND-194715
- `bip-tapscript-c2/test-vectors.json:192-198` — FND-194715
- `src/script/interpreter.cpp:378-403` — FND-194715
- `src/script/interpreter.cpp:1855-1881` — FND-194715
- `src/script/interpreter.h:343-344` — FND-194715
- `src/test/data/pq_script_assets.json:676-696` — FND-194715
- `src/test/data/pq_script_assets.json:984` — FND-194715
- `src/test/data/pq_script_assets.json:3151` — FND-194715
- `src/test/data/pq_script_assets.json:3281` — FND-194715
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-194715
- `src/test/script_tests.cpp:1722-1729` — FND-194715
- `src/test/large_stack_item_tests.cpp:34-49` — FND-194715
- `src/test/large_stack_item_tests.cpp:169-202` — FND-194715
- `test/functional/feature_tapscript_c2.py:329-349` — FND-194715
- `test/functional/feature_tapscript_c2.py:393-398` — FND-194715
- `test/functional/feature_p521_tapscript.py:227-238` — FND-194715
- `test/functional/feature_taproot.py:750-816` — FND-194715
- `test/functional/feature_taproot.py:1157-1161` — FND-194715
- `test/functional/feature_p2mr.py:154-158` — FND-194715
- `test/functional/feature_p2mr.py:304-314` — FND-194715
- `test/functional/feature_p2mr.py:350-365` — FND-194715

## Suggested fix for FND-192550

Add rows like the P-521 ones in test/functional/feature_p521_tapscript.py, lines 127-148: one SHRINCS signature checked via OP_2DUP at an exact budget and one unit short, stateful and stateless.

## Suggested fix for FND-194798

Add a passing exact-budget and failing one-byte-short pair whose final depleting check is OP_CHECKSIGADD on a 48-byte stateful and stateless SHRINCS key and on a 66-byte P-521 key, in Taproot and P2MR leaves.

## Suggested fix for FND-194428

Add a c2 and script-asset entry from a fresh depth-1 key: a 548-byte stateful signature plus a non-zero hash-type byte, 549 bytes starting 0xfe, expected to succeed; include a 549-byte mutation ending 0x00 to pin early hash-type rejection at that boundary.

## Suggested fix for FND-194715

Add a valid 65-byte explicit-hash-type BIP340 signature under a 32-byte key in a 0xc2 leaf to both vector files and the functional tests, and add the matching trailing-0x00 rejection case.
