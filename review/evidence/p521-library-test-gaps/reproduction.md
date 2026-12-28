# Reproduction — Add P-521 library tests for NULL aux signing, tweak aliasing, and SHAKE256 scalar reduction

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`

## Cited source locations

- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:12-21` (`p521_schnorr_mask_secret: zero32 and aux_rand32 != NULL ? aux_rand32 : zero32 at L20`) — FND-196760
- `src/secp521r1/p521/include/secp521r1_schnorrsig.h:16-18` (`comment: aux_rand32 may be NULL (treated as 32 zero bytes)`) — FND-196760
- `src/secp521r1/p521/src/test_verify.c:563-565` (`test_roasbeef_vectors: aux {31:4}, only pinned call of secp521r1_schnorrsig_sign, compared to p521_r`) — FND-196760
- `src/test/p521_tests.cpp:53-75` (`library_vectors: parse and secp521r1_schnorrsig_verify only, no sign call`) — FND-196760
- `src/test/p521_tests.cpp:78-115` (`bip_vectors: P521Verify on 32-byte rows and mutations only`) — FND-196760
- `src/test/data/p521_schnorr_vectors.json:2` (`row 1: secret key 3, zero aux, 32-byte zero message, valid true`) — FND-196760
- `test/functional/test_framework/p521.py:126-128` (`sign(msg, seckey, aux_rand=bytes(32)) and the len(aux_rand) != 32 guard`) — FND-196760
- `src/test/CMakeLists.txt:78-82` (`test_bitcoin sources: p521_tests.cpp at L80, test_verify.c absent`) — FND-196760
- `src/crypto/p521/CMakeLists.txt:10-14` (`bitcoin_p521 OBJECT library: secp521r1.c and two table files only`) — FND-196760
- `bip-p521-schnorr/gen_vectors.py:38-45` (`cases[0]: secret key 3, bytes(32) aux passed explicitly, 32-byte zero message`) — FND-196760
- `bip-p521-schnorr/test-vectors.csv:1-2` (`header and row index 0, the zero-aux signing row p521_schnorr_vectors.json row 1 replays`) — FND-196760
- `src/secp521r1/p521/src/p521_impl.h:722-738` (`secp521r1_ec_pubkey_tweak_add applies tweak before memset and comments overlap guard`) — FND-197920
- `src/secp521r1/p521/src/test_verify.c:1214-1235` (`boundary tweak tests use separate zero66, bad_keys[1], neg_sk arrays`) — FND-197920
- `src/secp521r1/p521/include/secp521r1.h:89-92` (`secp521r1_pubkey exposes unsigned char data[132]`) — FND-197920
- `src/test/p521_tests.cpp:52-118` (`library_vectors / bip_vectors`) — FND-189962
- `test/functional/test_framework/p521.py:100-116` (`expand / hash_to_scalar`) — FND-189962

## Suggested fix for FND-196760

Add one pinned sign call with `aux_rand32 = NULL` for secret key 3 and the
32-byte zero message, asserting the output equals row 1 of
`p521_schnorr_vectors.json`, and a Python call `p521.sign(msg, sk)` with its
default that compares the same bytes.

## Suggested fix for FND-197920

Add a test using a valid key whose nonzero bytes encode a scalar below the group order, call the tweak helper with the tweak pointer aliasing the key bytes, and compare the result with the same tweak in a separate buffer. Include a cancellation case and assert the output bytes are all zero after a failed tweak.

## Suggested fix for FND-189962

Add a test case to src/test/p521_tests.cpp that computes a
SHAKE256 expansion with the libp521/v4 framing and compares
the 66-byte result reduced modulo n against independently
computed vectors from test/functional/test_framework/p521.py,
covering at least the nonce and challenge derivations.
