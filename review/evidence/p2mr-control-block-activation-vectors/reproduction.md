# Reproduction — Add P2MR vectors for control-bit checks on 0xc2, deep paths under 0xc2/0xc4, and pre-activation acceptance

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`
- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:6517-6536` (`entry 121 (p2mr/inactive), the file's one P2MR spend listed with P2MR off`) — FND-186517
- `src/test/data/pq_script_assets.json:2868-2951` (`entries 90-93, P2MR failures decided by P2MR's structure checks`) — FND-186517
- `src/test/data/pq_script_assets.json:6420-6516` (`entries 116-120, P2MR failures decided by P2MR's structure checks`) — FND-186517
- `src/test/pq_script_assets_tests.cpp:97-120` (`pq_script_assets (own, only-required, subset and superset runs)`) — FND-186517
- `src/script/interpreter.cpp:2222-2260` (`VerifyWitnessProgram (P2MR branch and the fallback for unknown programs)`) — FND-186517
- `test/functional/feature_p2mr.py:282-292` (`P2MRTest.run_test (spend before activation)`) — FND-186517
- `test/functional/test_framework/script_assets.py:5-37` (`AssetDump (purpose of the file and meaning of requires)`) — FND-186517
- `test/functional/p2p_segwit.py:1349-1355` (`test_segwit_versions (leaves out 32-byte version 2 programs)`) — FND-186517
- `test/functional/feature_taproot.py:869-871` (`spenders_taproot_active (leaves out 32-byte version 2 programs)`) — FND-186517
- `src/test/p2mr_tests.cpp:78-93` (`script_vectors (comparison: asserts each vector passes with P2MR off)`) — FND-186517
- `src/test/data/pq_script_assets.json:2868-2888` (`row 90, p2mr/secp: lowest bit of the control byte unset (control byte 0xc0)`) — FND-187369
- `src/test/data/pq_script_assets.json:18` (`row 0 control block, 0xc2 in a P2TR (witness v1) spend`) — FND-187369
- `src/test/data/pq_script_assets.json:3080-3100` (`row 100, p2mr/shrincs valid spend, control byte 0xc3`) — FND-187369
- `src/test/pq_script_assets_tests.cpp:99-119` (`pq_script_assets: failure rows compared by ScriptErrorString`) — FND-187369
- `src/script/interpreter.cpp:2238-2251` (`VerifyWitnessProgram P2MR: control size, bit 0 check, masked tapleaf hash, root`) — FND-187369
- `src/script/script_error.cpp:128-129` (`SCRIPT_ERR_P2MR_CONTROL_BIT string`) — FND-187369
- `test/functional/feature_p2mr.py:194-196` (`bad_bit built from the secp (0xc0) leaf control block`) — FND-187369
- `bip-0360.mediawiki:230` (`the last bit of c[0] is unused and must be 1`) — FND-187369
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1` (`p2mr_spend_control_byte_low_bit_zero uses control byte 0xc0`) — FND-187369
- `src/test/data/pq_script_assets.json:6400-6439` (`rows 115-116: P2MR Merkle path of 128 nodes accepted and 129 nodes refused, both under a 0xc0 leaf`) — FND-192083
- `test/functional/feature_p2mr.py:97-109` (`PathTree: leaf version fixed to LEAF_VERSION_TAPSCRIPT in the leaf hash (L101) and the leaf entry (L`) — FND-192083
- `test/functional/feature_p2mr.py:237-242` (`deep rows: a 128-node path and a 129-node path from PathTree`) — FND-192083
- `src/script/interpreter.cpp:2238-2246` (`P2MR path: control size check, control bit check, then leaf hash from the control byte`) — FND-192083
- `bip-0360.mediawiki:229-230` (`control block 1 + 32m bytes with m from 0 to 128, then the leaf version from the control byte`) — FND-192083

## Suggested fix for FND-186517

For each failing example, also run it with each rule it lists switched off, and require success. Alternatively, add the nine malformed spends to the file as valid examples with the new rules off.

## Suggested fix for FND-187369

Add a P2MR row that clears bit 0 of a valid 0xc3 control block on a 0xc2
leaf, such as row 100, and expects the control-bit error.

## Suggested fix for FND-192083

Add four rows: a 128-node path accepted and a 129-node path refused under 0xc2, and the same under 0xc4. In feature_p2mr.py the PathTree class (lines 97-109) fixes the version at 0xc0 in the leaf hash (line 101) and the leaf entry (line 104), so it needs a version argument used in both. The 0xc2 rows also need names in the REQUIRES table (lines 78-81).
