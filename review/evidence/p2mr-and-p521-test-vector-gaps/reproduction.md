# Reproduction — Add missing P521 key-length and P2MR control block / code separator test coverage

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`
- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/script/p521.cpp:26-31` (`P521Verify size guard: pubkey.size() != P521_PUBKEY_SIZE || sig.size() != P521_SIGNATURE_SIZE -> fal`) — FND-330658
- `src/secp521r1/p521/src/eckey_impl.h:56-76` (`length/prefix dispatch: size == 133 && (0x04|0x06|0x07) accepted via p521_ge_set_xy and p521_ge_is_v`) — FND-330658
- `src/test/p521_tests.cpp:103-114` (`bip_vectors size cases: 65-byte short key (L108) and 67-byte compressed key (L109-114) rejected; no `) — FND-330658
- `src/test/data/pq_script_assets.json:1-168` (`no pubkey field; no 133-byte (0x04-prefixed) element anywhere, though 67-byte compressed pushes (0x4`) — FND-330658
- `src/test/data/pq_script_assets.json:2787-6536` (`All 36 witness v2 P2MR entries (indices 86-121, prevout 5220...), none containing OP_CODESEPARATOR`) — FND-356186
- `src/test/data/pq_script_assets.json:393-433` (`Entries 19-20 (c2/codesep): witness v1 Taproot prevouts with OP_CODESEPARATOR at opcode index 0`) — FND-356186
- `src/test/data/pq_script_assets.json:7174-7214` (`Entries 153-154 (p521/tapscript): witness v1 Taproot prevouts with OP_CODESEPARATOR at opcode index `) — FND-356186
- `src/test/pq_script_assets_tests.cpp:75-121` (`pq_script_assets Boost unit test replaying only pq_script_assets.json`) — FND-356186
- `src/script/interpreter.cpp:558-563` (`EvalScriptImpl initializing m_codeseparator_pos to 0xFFFFFFFFUL`) — FND-356186
- `src/script/interpreter.cpp:1160-1169` (`OP_CODESEPARATOR setting execdata.m_codeseparator_pos = opcode_pos`) — FND-356186
- `src/script/interpreter.cpp:1677-1684` (`SignatureHashSchnorr serializing m_codeseparator_pos for all IsTapscript sigversions`) — FND-356186
- `src/script/interpreter.cpp:2222-2252` (`VerifyWitnessProgram witness version 2 P2MR dispatch into ExecuteTapleaf`) — FND-356186
- `src/test/data/pq_script_assets.json:2787-6536` (`All 36 P2MR rows (0-based indices 86-121): p2mr/secp, p2mr/leaf, p2mr/p521leaf, p2mr/p521nofn, p2mr/`) — FND-356372
- `test/functional/feature_p2mr.py:182-255` (`P2MRTest.run_test: 3-leaf tree control-block failures, single-leaf depth-0 tests, depth-129 and shor`) — FND-356372
- `src/script/interpreter.cpp:2086-2115` (`ComputeMerkleRootFromPath and ComputeP2MRMerkleRoot (empty path returns tapleaf_hash)`) — FND-356372
- `src/script/interpreter.cpp:2222-2251` (`VerifyWitnessProgram P2MR branch: root comparison at L2246 before ExecuteTapleaf at L2251`) — FND-356372
- `src/test/pq_script_assets_tests.cpp:74-122` (`pq_script_assets Boost unit test replaying src/test/data/pq_script_assets.json`) — FND-356372
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1456-1611` (`BIP 360 invalidSpending vectors (11 cases; none truncates a Merkle path or sends a 1-byte block to a`) — FND-356372
- `src/test/data/p2mr_script_vectors.json:1162-1169` (`Comparison row 145 ('Merkle branch too short'): truncates 161-byte control block to 129 bytes`) — FND-356372

## Suggested fix for FND-330658

Add a regression case to the verifier's unit test that expands a valid 66-byte packed66 key into its 133-byte uncompressed encoding (0x04, the 66-byte x, then the 66-byte y) and checks the verifier rejects it, mirroring the existing 67-byte compressed case.

## Suggested fix for FND-356186

Add a matched pair of witness version 2 P2MR entries to `src/test/data/pq_script_assets.json`: one valid spend executing `OP_CODESEPARATOR` before a signature check (ideally at a non-zero opcode position) and one invalid spend using the same script signed with default position `0xFFFFFFFF`.

## Suggested fix for FND-356372

Add a failure case in feature_p2mr.py spending the depth-1 secp leaf with its 1-byte prefix 0xc1 expecting Witness program hash mismatch, and regenerate pq_script_assets.json.
