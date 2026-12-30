# Reproduction — Strengthen script asset vectors for P2MR push form, 2SWAP/2ROT, and P-521 R parity

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` — FND-330643
- `src/script/script.cpp:258-274` — FND-330643
- `src/script/solver.cpp:142-215` — FND-330643
- `src/script/interpreter.cpp:2294-2304` — FND-330643
- `src/script/interpreter.cpp:2372-2379` — FND-330643
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-330643
- `src/test/script_standard_tests.cpp:125-143` — FND-330643
- `src/script/script_error.cpp:96-97` — FND-330643
- `src/test/script_tests.cpp:990-1022` — FND-330643
- `test/functional/feature_p2mr.py:90-105` — FND-330643
- `src/test/data/pq_script_assets.json:1142-1164` (`entry 54 c2/2swap: 600-byte item, three 0x01 items, script 72757575, 225-byte 0xc2 control, expected`) — FND-334766
- `src/test/data/pq_script_assets.json:1165-1189` (`entry 55 c2/2rot: same 600-byte item, five 0x01 items, script 71756d6d, expected success`) — FND-334766
- `src/test/pq_script_assets_tests.cpp:94-110` (`the only assertion is own == success; error strings and flag subsets are checked on failures`) — FND-334766
- `src/script/interpreter.cpp:866-888` (`OP_2ROT copy/erase/push_back and OP_2SWAP's two swaps`) — FND-334766
- `src/script/interpreter.cpp:53-68` (`CastToBool: forward scan, first non-zero byte wins unless it is a trailing 0x80`) — FND-334766
- `src/script/interpreter.cpp:2020-2028` (`RunWitnessScript: implicit cleanstack plus CastToBool of the single remaining item`) — FND-334766
- `test/functional/feature_tapscript_c2.py:289-290` (`the two leaves: OP_2SWAP + 3 drops, OP_2ROT + OP_DROP + 2 x OP_2DROP`) — FND-334766
- `test/functional/feature_tapscript_c2.py:442-445` (`the stacks: [big, 0x01 x3] for 2swap and [big] + [0x01] * 5 for 2rot`) — FND-334766
- `bip-tapscript-c2.md:509-513` (`c2/ group covers each opcode that copies or moves an element`) — FND-334766
- `bip-tapscript-c2/test-vectors.json:56-57` (`entries 54 and 55: the same two witnesses, scripts and controls as the fixture rows`) — FND-334766
- `src/test/data/pq_script_assets.json:1-7490` — FND-331652
- `src/test/data/pq_script_assets.json:7153-7173` — FND-331652
- `bip-p521-schnorr.md:100-108` — FND-331652
- `bip-p521-schnorr.md:54-55` — FND-331652
- `bip-tapscript-c2.md:218-222` — FND-331652
- `src/test/pq_script_assets_tests.cpp:69-122` — FND-331652
- `test/functional/feature_p521_tapscript.py:253-286` — FND-331652
- `test/functional/feature_p2mr.py:327-369` — FND-331652

## Suggested fix for FND-330643

Add a failure row spending a 35-byte prevout — OP_2 OP_PUSHDATA1 0x20 followed by a 32-byte root — with a non-empty witness under the WITNESS flag, expecting the error "Witness provided for non-witness script", since the output never enters the witness path. The existing test replays rows and rechecks failure rows under every flag superset, so no new machinery is needed.

## Suggested fix for FND-334766

Give the short items distinct bytes and end the leaf with a comparison the order changes. For 2SWAP: three drops, then compare with the byte 3. For 2ROT: compare the item it moves to the top with the byte 2, park that result on the alt stack, drop the rest, restore it. Both leaves were run: the correct opcode passes, a reversed pair fails.

## Suggested fix for FND-331652

Add an invalid shared script row signed for a key whose packed66 nonce R has its parity bit flipped, with e and s recomputed for the flipped r, and a matching valid control using the unflipped R.
