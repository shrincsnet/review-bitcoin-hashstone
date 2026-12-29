# Reproduction — Validate byte-buffer parameters at entry in the SHRINCS Python reference

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/test_framework/crypto/shrincs.py`

## Cited source locations

- `bip-0363/impl/shrincs.py:1594-1744` (`slh_dsa_sign, slh_dsa_verify, shrincs_keygen, and shrincs_pubkey_from_seckey fixed-offset [66:82] sl`) — FND-300114
- `bip-0363/impl/shrincs.py:1788-1976` (`shrincs_sign and shrincs_verify check len(ctx) > 255 and prefix len(ctx) while concatenating full me`) — FND-300114
- `bip-0363.md:509-535` (`Normative Value Types byte-string definitions and inert typing.Annotated metadata`) — FND-300114
- `bip-0363.md:2881-2952` (`Normative slh_dsa_sign and slh_dsa_verify listings framing contextualized_msg with len(ctx)`) — FND-300114
- `bip-0363.md:3091-3130` (`Normative shrincs_keygen and shrincs_pubkey_from_seckey [66:82] fixed-offset slicing`) — FND-300114
- `bip-0363.md:3188-3389` (`Normative shrincs_sign and shrincs_verify 255-byte context rejection and cross-root bound_message fr`) — FND-300114
- `test/functional/test_framework/crypto/shrincs.py:1531-1680` (`Hashstone slh_dsa_sign, slh_dsa_verify, shrincs_keygen, and shrincs_pubkey_from_seckey [66:82] slici`) — FND-300114
- `test/functional/test_framework/crypto/shrincs.py:1682-1906` (`Hashstone shrincs_sf_leaf_select, shrincs_sign, and shrincs_verify len(ctx) framing and depth-0 stat`) — FND-300114
- `src/crypto/shrincs.h:33-35` (`C++ CONTEXT_SIZE_MAX = 255 constant`) — FND-300114
- `src/crypto/shrincs.cpp:69-71` (`C++ Bytes alias std::span<const unsigned char>`) — FND-300114
- `src/crypto/shrincs.cpp:255-293` (`C++ WriteContext and slh_dsa_verify framing raw byte span length static_cast<unsigned char>(ctx.size`) — FND-300114
- `src/crypto/shrincs.cpp:343-387` (`C++ shrincs::Verify enforces ctx.size() <= CONTEXT_SIZE_MAX and verifies raw byte spans`) — FND-300114
- `test/functional/feature_tapscript_c2.py:95-134` (`Functional-test ShrincsKey helper passing plain-byte sf_structure and default plain-byte CTX`) — FND-300114
- `test/functional/feature_p2mr.py:294-303` (`Functional-test shrincs_keys helper passing plain-byte sf_structure and b'bitcoin/tapscript'`) — FND-300114

## Suggested fix for FND-300114

Validate byte-buffer parameters at function entry before length checks, unpacking, or concatenation: require plain byte strings (or optionally coerce byte arrays and C-contiguous one-dimensional single-byte memory views), then enforce exact byte lengths and the 255-byte context bound.
