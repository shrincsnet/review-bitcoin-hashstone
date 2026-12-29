# Reproduction — Add P-521 Schnorr vectors for flipped R parity and wrong key/signature lengths

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/p521_tests.cpp`

## Cited source locations

- `bip-p521-schnorr/test-vectors.csv:2-24` (`23 rows; row 10 (line 12) flips R's parity bit and keeps row 1's s`) — FND-319083
- `bip-p521-schnorr.md:100-108` (`Verification steps 1-7 (full-point equation at step 6) and the equivalent R' form`) — FND-319083
- `bip-p521-schnorr/gen_vectors.py:52-64` (`both parities among valid rows (L52-54); row 10 built as sig[0] ^ 0x80 with s kept (L64)`) — FND-319083
- `bip-p521-schnorr/reference.py:139-149` (`verify: full-point comparison s*G == R + e*P at L149`) — FND-319083
- `bip-p521-schnorr/differential.py:29-57` (`mutate: bit flips and substitutions of an honest signature; nothing is re-signed`) — FND-319083
- `src/secp521r1/p521/src/p521_impl.h:925-959` (`p521_schnorr_verify_equation: Antipa path v*R + u*P - v*s*G = O with full R, fallback p521_ge_eq_var`) — FND-319083
- `src/test/p521_tests.cpp:78-115` (`bip_vectors: CSV rows through P521Verify plus bit flips of honest signatures; no re-signed flipped r`) — FND-319083
- `test/functional/test_framework/p521.py:143-153` (`verify: full-point comparison at L153`) — FND-319083
- `test/functional/feature_p521_tapscript.py:197-316` (`sign, set_witness, spend and test_keys: honest, altered or reused signatures only (subclassed by the`) — FND-319083
- `bip-p521-schnorr/differential.py:29-83` (`mutate and main keeping len(pk) == 66 and len(sig) == 132 without replaying test-vectors.csv`) — FND-319665
- `bip-p521-schnorr/libsecp521r1_verify.c:18-23` (`main caller-side pl == 66 && sl == 132 guard around secp521r1_ec_pubkey_parse and secp521r1_schnorrs`) — FND-319665
- `bip-p521-schnorr.md:97-102` (`Verification step 1 rejecting len(pk) != 66 or len(sig) != 132`) — FND-319665
- `src/secp521r1/p521/src/eckey_impl.h:55-79` (`p521_eckey_pubkey_parse accepting 66-byte packed, 67-byte compressed, and 133-byte uncompressed/hybr`) — FND-319665
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:104-131` (`secp521r1_schnorrsig_verify re-serializing pubkey to 66B packed66 and taking raw sig132 pointer with`) — FND-319665

## Suggested fix for FND-319083

Add an invalid row from a valid row's key: r = encode_point(−k·G), e computed over that r, s = k + e·d mod n. The evidence prints one for secret key 3.

## Suggested fix for FND-319665

Replay `test-vectors.csv` through the external verifier in `main` and add length-changing branches to `mutate` covering 0-byte, 64-byte, 65-byte, 67-byte compressed SEC1, and 133-byte uncompressed or hybrid SEC1 public keys alongside truncated and trailing-byte signatures.
