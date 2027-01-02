# Reproduction — Write unparseable bytes to secp521r1 outputs on failure

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/p521_impl.h`

## Cited source locations

- `src/secp521r1/p521/src/p521_impl.h:309-348` (`secp521r1_ec_pubkey_serialize: 0xFF fill of failed packed66 output L342-345`) — FND-391603
- `src/secp521r1/p521/src/p521_impl.h:417-435` (`secp521r1_ecdsa_signature_parse_compact: accepts 0x00^132 as r = s = 0`) — FND-391603
- `src/secp521r1/p521/src/p521_impl.h:547-598` (`secp521r1_ecdsa_sign_inner: r and s moved to zero L591-592 on failure`) — FND-391603
- `src/secp521r1/p521/src/p521_impl.h:600-616` (`secp521r1_ecdsa_sign: saves zero r and s L610-612 and returns ret`) — FND-391603
- `src/secp521r1/p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed: 0x00^66 parses as x = 0 with y_odd = 0`) — FND-391603

## Suggested fix for FND-391603

Fill these outputs with unparseable bytes on failure, as the packed-point serializer already does, and add a test that each failure output does not parse.
