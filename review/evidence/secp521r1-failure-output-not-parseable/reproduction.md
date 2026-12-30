# Reproduction — Fill secp521r1 Schnorr and adaptor failure outputs with an unparseable pattern

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `src/secp521r1/p521/src/p521_impl.h:336-348` — FND-333995
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:29-90` — FND-333995
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:133-205` — FND-333995
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:262-293` — FND-333995
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:105-121` — FND-333995

## Suggested fix for FND-333995

Fill sig132 and presig132 with 0xFF on every failure path (an R that never parses), as ec_pubkey_serialize already does, and add a test that the failure output of schnorrsig_sign does not parse.
