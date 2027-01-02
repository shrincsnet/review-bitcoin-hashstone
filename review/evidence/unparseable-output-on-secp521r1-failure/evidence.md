# Recorded evidence — Write unparseable bytes to secp521r1 outputs on failure

Question: Should secp521r1_ecdsa_sign, ecdsa_sign_recoverable, ellsq_create and musig_aggnonce_serialize fill their outputs with unparseable bytes on failure, as the packed66 pubkey serializer already does?

## FND-391603 — Hashstone r2 ECDSA sign, ellsq create and MuSig aggnonce serialize leave parseable zeroed failure outputs

- Severity: **low** · Reviews: 3
- Full record: [FND-391603](https://shrincs.review/findings/FND-391603/)

At hashstone r2, secp521r1_ecdsa_sign, secp521r1_ecdsa_sign_recoverable, secp521r1_ellsq_create and secp521r1_musig_aggnonce_serialize return 0 after writing zero bytes that their own parsers accept; the subtree applies its unparseable-failure rule only to packed66 pubkey serialization.

### What is happening

This finding is not about SHRINCS itself. secp521r1_ecdsa_sign saves a zero signature r = s = 0 on failure (p521_impl.h, lines 591-592 and 611-612), and secp521r1_ecdsa_signature_parse_compact accepts 132 zero bytes (lines 417-435). secp521r1_ecdsa_sign_recoverable does the same (recovery/main_impl.h, lines 117-118), as do secp521r1_ellsq_create on an invalid secret (ellsq/main_impl.h, line 348) and secp521r1_musig_aggnonce_serialize on an infinity point (musig/session_impl.h, lines 290-292); ellsq_decode and musig_aggnonce_parse accept the zeroed output.

### Why it matters

A caller that ignores the return value, or stores the output before checking it, holds a value its own parser accepts: a zero ECDSA signature r = s = 0, the fixed 2*SSWU(0) ell point, or an aggregate nonce of two valid (0, y_even) points. Callers that check the return are unaffected.
