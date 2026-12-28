# Reproduction — Add 0xc2 vectors for SHRINCS signature length and index-width boundaries

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `bip-tapscript-c2.md:151-225` (`Public key types table (L157) and Signature check steps 1-9 (L192-223)`) — FND-189972
- `bip-tapscript-c2.md:493-517` (`Test vectors section describing the 200 entries and c2/ (134), p521/ (50), p2mr/ (16) groups`) — FND-189972
- `bip-tapscript-c2/test-vectors.json:1-202` (`All 200 test vectors (stateful S+2 L8, S-1 L9; stateless entries L14, L15, L38, L41, L42, L89)`) — FND-189972
- `src/test/data/pq_script_assets.json:126-870` (`PR 6 shared script assets: stateful S+2/S-1 (L126-167) and stateless entries (L249-288, L752-772, L8`) — FND-189972
- `src/crypto/shrincs.h:23-48` (`SHRINCS size constants (STATEFUL_SIGNATURE_SIZE_MIN/MAX 548/4615, STATELESS_SIGNATURE_SIZE 5777) and`) — FND-189972
- `src/crypto/shrincs.cpp:44-56` (`SPHX_SIGNATURE_SIZE (5,776) and static_assert(1 + SPHX_SIGNATURE_SIZE == STATELESS_SIGNATURE_SIZE)`) — FND-189972
- `src/crypto/shrincs.cpp:262-268` (`slh_dsa_verify: exact SPHX_SIGNATURE_SIZE (5,776) length guard`) — FND-189972
- `src/crypto/shrincs.cpp:335-387` (`shrincs::SignatureSize and shrincs::Verify (early branch on indicator == FXMSS_HEIGHT)`) — FND-189972
- `src/test/shrincs_tests.cpp:24-126` (`reference_vectors (L44-62: bit-0 flips, cut/append on all 31 valid rows), signature_size (L98-110), `) — FND-189972
- `src/test/data/shrincs_vectors.json:1-353` (`44 crypto unit-test vectors (31 valid: 7 stateless sig[0]=255, 8 depth-1 stateful sig[0]=254)`) — FND-189972
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript: sig[0] == SHRINCS_STATELESS_INDICATOR weight charge (750 vs 160)`) — FND-189972
- `src/script/interpreter.cpp:1906-1928` (`GenericTransactionSignatureChecker::CheckShrincsSignature (shared len / len + 1 check)`) — FND-189972
- `src/script/script.h:74-88` (`SHRINCS_STATELESS_INDICATOR (255), VALIDATION_WEIGHT_SHRINCS_STATEFUL (160), VALIDATION_WEIGHT_SHRIN`) — FND-189972
- `test/functional/feature_tapscript_c2.py:338-423` (`SHRINCS OP_CHECKSIG, relay, and validation-weight attempts generating c2/ vectors`) — FND-189972
- `test/functional/feature_p2mr.py:295-325` (`P2MR 0xc2 SHRINCS tests (valid stateless 5,777B spend and relay; no stateless length/hash_type rejec`) — FND-189972
- `src/test/pq_script_assets_tests.cpp:72-122` (`pq_script_assets unit test checking verdict and ScriptErrorString over pq_script_assets.json`) — FND-189972
- `bip-0363/impl/shrincs.py:135-160` (`SPHX_SIGNATURE_SIZE and SHRINCS_SL_SIGNATURE_SIZE (1 + SPHX_SIGNATURE_SIZE = 5,777)`) — FND-189972
- `bip-0363/impl/shrincs.py:1885-1976` (`shrincs_verify: indicator == FXMSS_HEIGHT (255) stateless branch vs 0 <= indicator < 255 stateful br`) — FND-189972
- `bip-tapscript-c2.md:509-510` (`c2/ group description, stateful signatures up to depth 255 and leaf index width changes`) — FND-186324
- `bip-tapscript-c2/test-vectors.json:16-18` (`c2/single rows at leaf depths 8, 9 and 10 (failure witnesses, 660, 677 and 693 bytes)`) — FND-186324
- `bip-tapscript-c2/test-vectors.json:188-191` (`c2/deep rows at leaf depths 24, 25, 32 and 33 (918, 935, 1047 and 1063 bytes)`) — FND-186324
- `src/crypto/shrincs.cpp:335-340` (`SignatureSize with FXMSS_INDEX_BITS 32`) — FND-186324
- `src/script/interpreter.cpp:1910-1914` (`CheckShrincsSignature size check through shrincs::SignatureSize(sig[0])`) — FND-186324

## Suggested fix for FND-189972

Add invalid c2/ entries with sig[0] = 255 and sufficient sigops budget: 5,776 bytes, 5,779 bytes, 5,778 bytes with hash_type 0x00, and a corrupted 5,777-byte stateless signature.

## Suggested fix for FND-186324

Add a depth-17 stateful row (indicator 0xee, 806-byte signature) to the c2 vectors.
