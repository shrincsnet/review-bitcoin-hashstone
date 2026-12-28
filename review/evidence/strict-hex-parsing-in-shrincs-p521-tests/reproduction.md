# Reproduction — Make SHRINCS and P-521 unit tests reject malformed hex in vector files

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`
- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/test/shrincs_tests.cpp:30-45` (`reference_vectors: ParseHex of pubkey, msg, ctx, sig (L35-38), verdict check (L40), invalid rows ski`) — FND-196025
- `src/test/shrincs_tests.cpp:87-115` (`leaf_index_of_four_bytes and signature_size skip invalid rows (L93, L112)`) — FND-196025
- `src/test/p521_tests.cpp:33-42` (`ReadVectors: ParseHex of pubkey, msg, sig (L38-39)`) — FND-196025
- `src/test/p521_tests.cpp:56-118` (`library_vectors size gate (L63), counts (L69-70); bip_vectors 32-byte filter (L85), verdict (L88), c`) — FND-196025
- `src/test/p521_tests.cpp:132-158` (`p521_signature_cache skips invalid rows (L134), count (L158)`) — FND-196025
- `src/test/data/shrincs_vectors.json:2-353` (`44 rows; other-context rows 29 and 33 at L234-241 and L266-273`) — FND-196025
- `src/test/data/p521_schnorr_vectors.json:2-20` (`19 rows; 16 with a 32-byte message, including all 14 invalid rows`) — FND-196025
- `src/crypto/shrincs.cpp:335-386` (`Verify: key size (L345), empty signature (L350), stateless call (L356), exact size (L361), leaf inde`) — FND-196025
- `src/crypto/shrincs.cpp:262-274` (`slh_dsa_verify: size check (L264), stateless message and context binding (L269-274)`) — FND-196025
- `src/script/p521.cpp:23-33` (`P521Verify: 66-byte key and 132-byte signature gate (L29)`) — FND-196025

## Suggested fix for FND-196025

Decode with TryParseHex of uint8_t in both files and require a value. IsHex alone would reject the legitimate empty msg and ctx strings.
