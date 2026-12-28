# Reproduction — Add 0xc2 vectors for large scripts, truncated PUSHDATA, opcode 0xff and OP_SUCCESSx ordering

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:247-255` (`Resource limits table: script size and non-push opcode count not limited for leaf 0xc2`) — FND-196745
- `bip-tapscript-c2/test-vectors.json:41-42` (`row 39 c2/mix_stateless valid 237 non-push opcodes and row 40 failure budget pair`) — FND-196745
- `bip-tapscript-c2/test-vectors.json:70-70` (`row 68 c2/push_max 6010-byte leaf script, largest in file`) — FND-196745
- `src/script/interpreter.cpp:551-557` (`MAX_SCRIPT_SIZE check restricted to BASE and WITNESS_V0`) — FND-196745
- `src/script/interpreter.cpp:577-583` (`MAX_OPS_PER_SCRIPT count restricted to BASE and WITNESS_V0`) — FND-196745
- `bip-tapscript-c2.md:105-115` — FND-196782
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-196782
- `src/script/script.cpp:361-410` — FND-196782
- `src/script/interpreter.cpp:2032-2050` — FND-196782
- `src/script/interpreter.cpp:2133-2144` — FND-196782
- `src/script/interpreter.h:214-219` — FND-196782
- `src/script/interpreter.h:258-260` — FND-196782
- `src/script/script_error.cpp:40-41` — FND-196782
- `test/functional/feature_taproot.py:1156-1216` — FND-196782
- `test/functional/feature_tapscript_c2.py:265-326` — FND-196782
- `test/functional/feature_tapscript_c2.py:452-459` — FND-196782
- `test/functional/feature_p2mr.py:305-317` — FND-196782
- `test/functional/feature_p2mr.py:336-363` — FND-196782
- `test/functional/test_framework/script.py:37-38` — FND-196782
- `test/functional/test_framework/script.py:441-459` — FND-196782
- `src/test/script_tests.cpp:988-1027` — FND-196782
- `src/test/data/pq_script_assets.json:1-7490` — FND-196782
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-196782
- `src/test/large_stack_item_tests.cpp:25-77` — FND-196782
- `src/test/large_stack_item_tests.cpp:120-208` — FND-196782
- `src/test/fuzz/script_interpreter.cpp:19-48` — FND-196782
- `src/test/fuzz/script_flags.cpp:27-78` — FND-196782
- `bip-tapscript-c2.md:105-132` — FND-199873
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-199873
- `src/script/script.cpp:413-419` — FND-199873
- `src/script/script.h:239` — FND-199873
- `src/script/interpreter.cpp:2032-2050` — FND-199873
- `src/script/interpreter.cpp:1329-1331` — FND-199873
- `src/script/interpreter.cpp:567-612` — FND-199873
- `src/test/data/pq_script_assets.json:1-7490` — FND-199873
- `test/functional/feature_tapscript_c2.py:299-310` — FND-199873
- `test/functional/feature_tapscript_c2.py:452-470` — FND-199873
- `src/test/script_tests.cpp:1631-1641` — FND-199873
- `bip-tapscript-c2.md:105-121` (`Validation steps in specified order: step 1 input validity before step 2 OP_SUCCESSx scan`) — FND-199555
- `src/script/interpreter.cpp:2210-2220` (`v1 Taproot script path: control size, tapleaf hash, VerifyTaprootCommitment MISMATCH, then ExecuteTa`) — FND-199555
- `src/script/interpreter.cpp:2240-2251` (`v2 P2MR: control checks, control bit, Merkle root comparison MISMATCH, then ExecuteTapleaf`) — FND-199555
- `src/script/interpreter.cpp:2032-2050` (`ExecuteWitnessScript OP_SUCCESSx pre-scan, reached only via ExecuteTapleaf`) — FND-199555
- `test/functional/feature_tapscript_c2.py:183-200` (`control() always builds the valid control block; attempt() appends script and control`) — FND-199555
- `test/functional/feature_tapscript_c2.py:305-313` (`the only OP_SUCCESSx leaves: success_wins, success_d2, c0_success`) — FND-199555
- `test/functional/feature_p2mr.py:186-202` (`secp OP_CHECKSIG leaf and future 0xc4 OP_FALSE leaf; the only commitment-mismatch cases`) — FND-199555
- `bip-tapscript-c2/test-vectors.json:1-202` (`200 entries; rows 74-75 OP_SUCCESSx success; rows 146-147 c2 parity mismatch`) — FND-199555
- `src/test/data/pq_script_assets.json:1-7490` (`168 entries; rows 74-75 OP_SUCCESSx success; rows 93-94 and 119-120 mismatch`) — FND-199555
- `test/functional/feature_taproot.py:1156-1161` (`future-leaf loop skips 0xc2 as tested in feature_tapscript_c2.py`) — FND-199555
- `test/functional/feature_taproot.py:1183-1212` (`OP_SUCCESSx spenders are 2-tuple leaves (leaf version 0xc0)`) — FND-199555
- `test/functional/test_framework/script.py:864-880` (`taproot_tree_helper gives a 2-tuple leaf LEAF_VERSION_TAPSCRIPT (0xc0)`) — FND-199555
- `src/test/script_tests.cpp:775-779` (`WITNESS_PROGRAM_MISMATCH only in P2WSH and P2WPKH v0 cases`) — FND-199555
- `src/test/script_tests.cpp:1729` (`0xc2 used only in a ComputeTapleafHash check`) — FND-199555

## Suggested fix for FND-196745

Add a valid c2 spend with a leaf script over 10,000 bytes, such as repeated OP_1 OP_DROP ending in OP_1, within standard weight and stack limits; keep a distinct >201-opcode row so both limits stay pinned.

## Suggested fix for FND-196782

Add one case for each of PUSHDATA1, PUSHDATA2 and PUSHDATA4 in a leaf version 0xc2, with the script ending before the length bytes are complete, expecting BAD_OPCODE; matching vector rows would let independent implementations check the same rule.

## Suggested fix for FND-199873

Add three cases to both vector files and to feature_tapscript_c2.py: a lone ff expected to fail with the bad-opcode error; 00 63 ff 68 51 expected to succeed; and ff 50 expected to succeed through the OP_SUCCESSx pre-scan.

## Suggested fix for FND-199555

Add one c2 vector, and the matching functional case, built from an OP_SUCCESSx 0xc2 leaf with a flipped Merkle path or a wrong internal key, expecting the program mismatch error.
