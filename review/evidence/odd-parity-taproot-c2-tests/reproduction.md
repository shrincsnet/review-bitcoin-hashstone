# Reproduction — Test Taproot leaf 0xc2 spends under odd output-key parity deterministically

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p521_tapscript.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` (`168 rows: 86 c2 and 46 p521 P2TR rows all with even control bytes, 36 p2mr rows (11 with 0xc3)`) — FND-243267
- `test/functional/feature_tapscript_c2.py:183-185` (`TapscriptC2Test.control sets control[0] to info.version + self.tap.negflag`) — FND-243267
- `test/functional/feature_tapscript_c2.py:324-327` (`Single Taproot output constructed from compute_xonly_pubkey(generate_privkey())[0]`) — FND-243267
- `test/functional/feature_p521_tapscript.py:111-137` (`KeyCase.__init__ builds one Taproot output from generate_privkey()`) — FND-243267
- `test/functional/feature_taproot.py:1155-1161` (`Future-leaf loop explicitly skips LEAF_VERSION_TAPSCRIPT_C2 (0xc2)`) — FND-243267
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets Boost test replays json_tests::pq_script_assets only`) — FND-243267
- `src/test/large_stack_item_tests.cpp:50-68` (`Spend() constructs only P2MR witness v2 outputs with control {TAPROOT_LEAF_TAPSCRIPT_C2 | 1}`) — FND-243267
- `src/script/interpreter.cpp:2117-2148` (`VerifyTaprootCommitment passes control[0] & 1; ExecuteTapleaf dispatches masked leaf_version`) — FND-243267
- `src/script/interpreter.cpp:2208-2252` (`VerifyWitnessProgram Taproot script-path (L2215, L2220) vs P2MR branch (L2244-2251)`) — FND-243267
- `src/policy/policy.cpp:341-355` (`IsWitnessStandard masks control_block[0] with TAPROOT_LEAF_MASK to select the 0xc2 item limit`) — FND-243267
- `test/functional/feature_p521_tapscript.py:204-208` (`P521TapscriptTest.set_witness sets control[0] to info.version + case.tap.negflag`) — FND-243267
- `test/functional/test_runner.py:107-109` (`BASE_SCRIPTS lists feature_p521_tapscript.py, feature_p2mr.py, feature_tapscript_c2.py without fixed`) — FND-243267
- `bip-tapscript-c2.md:92-98` (`Leaf version 0xc2 applicability condition c[0] & 0xfe = 0xc2`) — FND-243267
- `bip-tapscript-c2/test-vectors.json:145-148` (`BIP parity rows: SHRINCS 0xc3 success, P-521 0xc3 success, and both parity-mismatch failures`) — FND-243267

## Suggested fix for FND-243267

Build outputs of both parities in feature_tapscript_c2.py and feature_p521_tapscript.py (as in feature_taproot.py lines 1710-1717), or add odd-parity Taproot 0xc2 block and relay checks and regenerate src/test/data/pq_script_assets.json.
