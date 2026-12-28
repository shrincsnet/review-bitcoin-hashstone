# Reproduction — Add SHRINCS tests for zero-root keys, 49-byte keys and over-long contexts

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `bip-0363.md:2995-3004` (`Disabling a signing component with zeros(16)`) — FND-198102
- `bip-0363.md:3304-3330` (`shrincs_verify rejects only non-48-byte keys, then splits components`) — FND-198102
- `bip-tapscript-c2/test-vectors.json:1-200` (`200 rows; 15 distinct 48-byte script pushes, none with a zero third`) — FND-198102
- `src/test/data/pq_script_assets.json:1-168` (`168 rows; 10 distinct 48-byte script pushes, none with a zero third`) — FND-198102
- `src/test/data/shrincs_vectors.json:1-44` (`44 rows, 6 distinct pubkeys, none with a zero third`) — FND-198102
- `src/crypto/shrincs.cpp:343-357` (`Verify checks 48-byte length only, splits pk_seed, sl_root, sf_root`) — FND-198102
- `src/script/interpreter.cpp:1906-1928` (`CheckShrincsSignature: length, hash type, message, verify`) — FND-198102
- `src/crypto/shrincs.cpp:343-349` — FND-193349
- `src/crypto/shrincs.h:24-25` — FND-193349
- `src/test/shrincs_tests.cpp:24-77` — FND-193349
- `src/test/shrincs_tests.cpp:112-126` — FND-193349
- `src/test/data/shrincs_vectors.json:1-353` — FND-193349
- `src/test/data/pq_script_assets.json:544-620` — FND-193349
- `bip-0363.md:3326-3331` — FND-193349
- `bip-0363/impl/shrincs.py:1921-1926` — FND-193349
- `bip-tapscript-c2.md:152-168` — FND-193349
- `src/crypto/shrincs.cpp:343-361` (`shrincs::Verify: key size, ctx.size() > CONTEXT_SIZE_MAX (line 346, the only context-length check), `) — FND-192496
- `src/crypto/shrincs.cpp:255-260` (`WriteContext: 0x00, the context length cast to one byte, then the context bytes`) — FND-192496
- `src/crypto/shrincs.cpp:270-277` (`slh_dsa_verify inner hash (context then sf_root then message) and outer hash, which takes the inner `) — FND-192496
- `src/crypto/shrincs.cpp:373-386` (`stateful inner hash (leaf, context, then sl_root then message), outer hash and root comparison`) — FND-192496
- `src/crypto/shrincs.cpp:335-341` (`SignatureSize: indicator 0 gives 1 + 16 + 4 + 2 + 512 + 255 * 16 = 4615 (N line 22, WOTS_C_CHAINS_SI`) — FND-192496
- `src/crypto/shrincs.h:24-34` (`PUBKEY_SIZE (pk_seed, sl_root, sf_root), STATEFUL_SIGNATURE_SIZE_MAX 4615, CONTEXT_SIZE_MAX 255`) — FND-192496
- `src/test/shrincs_tests.cpp:124-125` (`malformed_input: the only 256-byte-context call, with a 548-byte all-zero signature (indicator 0)`) — FND-192496
- `src/test/shrincs_tests.cpp:66-72` (`reference_vectors changed-context step: appends a byte below 255, flips a bit at 255`) — FND-192496
- `src/test/shrincs_tests.cpp:98-110` (`signature_size: asserts SignatureSize(0) == 4615`) — FND-192496
- `src/test/shrincs_tests.cpp:130-131` (`the same 256-byte-context call in the node tree (six include lines shift it)`) — FND-192496
- `src/test/shrincs_tests.cpp:72-78` (`the same changed-context step in the node tree`) — FND-192496
- `src/test/data/shrincs_vectors.json` (`44 vectors; context lengths 0, 1, 10, 17 and 255 only`) — FND-192496
- `src/script/interpreter.cpp:1826-1827` (`the node's only caller passes the fixed 17-byte context bitcoin/tapscript`) — FND-192496
- `bip-0363.md:3010-3011` (`Contexts: a signature made with one ctx is invalid under any other context value`) — FND-192496
- `bip-0363.md:3321-3335` (`shrincs_verify: a context over 255 bytes is not valid and is rejected (inputs list and first check)`) — FND-192496
- `bip-0363/impl/shrincs.py:1918-1919` (`reference shrincs_verify returns False when len(ctx) > 255 (shrincs_sign refuses at lines 1835-1836)`) — FND-192496

## Suggested fix for FND-198102

Add cases for both disabled shapes: a stateless signature that
verifies under a key with sf_root = zeros(16), a stateful
signature that verifies under a key with sl_root = zeros(16),
and failing counterparts signed by the disabled component. A
zero pk_seed case, valid or failing, would pin that component
too.

## Suggested fix for FND-193349

Add a negative check next to line 73 for a 49-byte key formed by appending a byte, and optionally a vector whose three 16-byte chunks are swapped.

## Suggested fix for FND-192496

Add a negative case built from the wrap: sign an empty context and the message pad || root || msg, then check that the same signature over msg with context root || pad (256 bytes) is rejected, in both modes.
