# Reproduction — Add SHRINCS leaf-index boundary and Merkle-climb vectors across all depths

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `bip-0363.md:3352-3357` — FND-194406
- `bip-XXXX.md:3308-3313` — FND-194406
- `src/crypto/shrincs.cpp:359-370` — FND-194406
- `src/test/shrincs_tests.cpp:24-126` — FND-194406
- `src/test/data/shrincs_vectors.json:1-354` — FND-194406
- `src/test/data/shrincs_vectors.json:106-113` — FND-194406
- `src/test/data/shrincs_vectors.json:298-305` — FND-194406
- `src/test/data/pq_script_assets.json:1-7490` — FND-194406
- `src/test/shrincs_tests.cpp:134-189` — FND-194406
- `test/functional/feature_tapscript_c2.py:120-133` — FND-194406
- `test/functional/feature_tapscript_c2.py:327-357` — FND-194406
- `test/functional/test_framework/crypto/shrincs.py:1715-1726` — FND-194406
- `test/functional/feature_p2mr.py:294-325` — FND-194406
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-194406
- `src/crypto/shrincs.cpp:46-56` (`FXMSS_HEIGHT (255), FXMSS_INDEX_BITS (32), WOTS_C_CONSTANT_SUM (240), size static_asserts`) — FND-193444
- `src/crypto/shrincs.cpp:295-331` (`wots_c_pubkey_from_sig (sum != 240 check at L304) and fxmss_pubkey_from_sig (Merkle climb at L325-32`) — FND-193444
- `src/crypto/shrincs.cpp:335-387` (`SignatureSize and Verify: size check L361, leaf_index decode L365-369, range gate L370, H_msg_sf L37`) — FND-193444
- `src/test/shrincs_tests.cpp:24-77` (`reference_vectors (including byte-flip loop L45-49)`) — FND-193444
- `src/test/shrincs_tests.cpp:81-126` (`leaf_index_of_four_bytes (L81-94), signature_size (L98-110), malformed_input (L112-126)`) — FND-193444
- `src/test/data/shrincs_vectors.json:290-305` (`row 36 (valid balanced depth 3, index 0x02) and row 37 (invalid balanced depth 3, index 0x0a)`) — FND-193444
- `src/test/data/pq_script_assets.json:1-7490` (`168 script asset entries containing 29 stateful SHRINCS witness signatures (23 exact-length, 6 with `) — FND-193444
- `src/test/shrincs_tests.cpp:134-189` (`shrincs_signature_cache (PR 7 addition: depth 1, leaf_index 1)`) — FND-193444
- `test/functional/feature_tapscript_c2.py:120-133` (`ShrincsKey (unbalanced keys only, leaf_index 0 or 1); L434 synthetic invalid sig has depth 1, index `) — FND-193444
- `test/functional/feature_p2mr.py:294-325` (`shrincs_keys (unbalanced depth-4 key at L298, invalid sig bytes([254]) + b'\x01'*547 at L311)`) — FND-193444
- `bip-0363.md:3343-3377` (`shrincs_verify stateful path and leaf_index >= 2**leaf_depth rejection (L3356-3357)`) — FND-193444
- `src/crypto/shrincs.cpp:321-331` (`fxmss_pubkey_from_sig: ancestor_index and side bit at L328`) — FND-196518
- `src/crypto/shrincs.cpp:336-342` (`SignatureSize: leaf_index_size (min(depth,32)+7)/8`) — FND-196518
- `src/test/data/shrincs_vectors.json:1-353` (`44 rows; 24 valid stateful rows with indexes 0, 1, 2, 5, 7`) — FND-196518
- `src/test/data/pq_script_assets.json` (`168 rows; 11 valid stateful SHRINCS signatures, all index 1`) — FND-196518

## Suggested fix for FND-194406

Add at each of the 28 depths one accepted signature with leaf_index = 2**leaf_depth - 1 and one rejected signature with leaf_index = 2**leaf_depth that fails only at the range check. Choose the authentication-path nodes and derive the matching root, so no 2**leaf_depth-leaf tree is built.

## Suggested fix for FND-193444

Add synthetic negative vectors across index widths one to four (depths 3, 9, 17, and 31, `leaf_index = 2^leaf_depth`) whose `sf_root` matches the out-of-range climb and whose counter satisfies sum 240, so only line 370 rejects them.

## Suggested fix for FND-196518

One row: depth 32 (indicator 223, four index bytes, 1047-byte signature) with
`leaf_index` 0xFFFFFFF8. Bits 3 to 31 are one, the range gate holds, and the
node is a right child at every level 3 to 31.
