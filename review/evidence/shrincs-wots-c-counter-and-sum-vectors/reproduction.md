# Reproduction — Add WOTS+C grind-counter and sum-240 vectors and derive the constant sum from the width

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/crypto/shrincs.cpp`

## Cited source locations

- `src/crypto/shrincs.cpp:144-153` (`Hasher::Grind; called from wots_c_pubkey_from_sig L295-316 (ReadBE16 counter L298, Grind call L300)`) — FND-186486
- `src/test/data/shrincs_vectors.json:1-353` (`all valid stateful vectors: grinding counters 1 to 207, high byte zero`) — FND-186486
- `src/test/shrincs_tests.cpp:24-77` (`reference_vectors, byte-flip loop L44-49`) — FND-186486
- `bip-0363/impl/shrincs.py:483-498` (`H_grind; wots_c_grind_to_constant_sum L858-883 (counters 0 to 2**16 - 1, L878)`) — FND-186486
- `src/crypto/shrincs.cpp:295-304` (`wots_c_pubkey_from_sig: Grind call L300, Nibbles<WOTS_C_CHAIN_COUNT> L301, sum check L302-304; final`) — FND-190068
- `src/crypto/shrincs.cpp:102-166` (`Hasher::Finish L102-109, Hasher::Grind L144-153, Nibbles L156-166`) — FND-190068
- `src/test/data/shrincs_vectors.json:1-353` (`44 vectors: 24 valid and 9 invalid stateful; no vector rejected only by the sum check`) — FND-190068
- `src/test/shrincs_tests.cpp:24-126` (`reference_vectors (byte-flip loop L44-49, key, cut, extension, message and context cases L50-73), le`) — FND-190068
- `test/functional/test_framework/crypto/shrincs.py:461-476` (`H_grind ([:16]); WOTS_C_CONSTANT_SUM L118-122; base_2b L57-90; wots_c_map_digest L824-851`) — FND-190068
- `src/test/shrincs_tests.cpp:30-189` (`PR 7 copy: same reference_vectors test (L30-83) plus shrincs_signature_cache (L134-189), which flips`) — FND-190068
- `test/spec/vectors/wots_c.kat:130-179` (`wots_c_map_digest counter 0 -> none (L138-144); wots_c_pubkey_from_sig counter zeroed, chains kept -`) — FND-190068
- `src/crypto/shrincs.cpp:24-56` — FND-199376
- `src/crypto/shrincs.cpp:156-165` — FND-199376
- `src/params.h:16-22` — FND-199376
- `src/wots.c:132-141` — FND-199376
- `bip-0363.md:1636-1650` — FND-199376

## Suggested fix for FND-186486

Add valid stateful vectors whose smallest counter is above 255, and ideally one above 511, from the same reference signer. The nine signatures in this finding's evidence are an example.

## Suggested fix for FND-190068

Add invalid stateful vectors signed with honest chains at a counter whose index sum is above 240, and one below; only the sum check rejects them. libshrincs's test vectors already have such cases.

## Suggested fix for FND-199376

Derive the constant from the width and count with the BIP formula (or add a static_assert comparing it), replace the comment with the exact formula, and add a static_assert that the digit splitting matches the width.
