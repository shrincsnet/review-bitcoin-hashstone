# Reproduction — Run SHRINCS vectors under every available SHA-256 implementation

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/crypto/shrincs.cpp:97-126` (`Hasher and Hasher::Tweaked: every hash call goes through CSHA256`) — FND-198939
- `src/test/shrincs_tests.cpp:18-34` (`shrincs_tests suite fixture and reference_vectors shrincs::Verify call`) — FND-198939
- `src/test/shrincs_tests.cpp:112-126` (`malformed_input: the other test calls shrincs::Verify only`) — FND-198939
- `src/test/CMakeLists.txt:105-109` (`shrincs_tests.cpp in the test_bitcoin source list`) — FND-198939
- `src/test/data/shrincs_vectors.json:2-8` (`vector rows carry only pubkey, msg, ctx, sig, valid; no backend field`) — FND-198939
- `src/secp521r1/p521/src/test_verify.c:1-17` (`subtree test suite is the P-521 public-API suite and includes no SHA-256 header`) — FND-198939

## Suggested fix for FND-198939

Add a test that asks the detector for each implementation in turn (standard, SSE4, SHA-NI, and the ARMv8 code on ARM), re-runs the same rows with each, and checks that the verdicts agree; or run the existing rows once per compiled implementation.
