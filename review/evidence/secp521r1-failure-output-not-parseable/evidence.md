# Recorded evidence — Fill secp521r1 Schnorr and adaptor failure outputs with an unparseable pattern

Question: Should secp521r1 schnorrsig_sign, adaptor_presign and adaptor_adapt write 0xFF instead of zeros to their outputs on failure?

## FND-333995 — Hashstone secp521r1 Schnorr and adaptor signers still zero-fill failed outputs into well-formed signatures

- Severity: **low** · Reviews: 3
- Full record: [FND-333995](https://shrincs.review/findings/FND-333995/)

The r2 subtree fills failed packed66 serialization with 0xFF because 0x00^66 is a valid point, but schnorrsig_sign (L44, L86), adaptor_presign (L150, L202) and adaptor_adapt (L276, L287) still write 132 zero bytes on failure, which parse as R = (0, +sqrt(b)) and s = 0.

### What is happening

The signing functions were not changed: on failure they write 132 zero bytes, whose R half is the valid point (0, +sqrt(b)) and whose s half is the in-range scalar 0.

### Why it matters

A caller that ignores the return value, or that stores the buffer before checking it, keeps a well-formed signature or presignature instead of an obviously invalid one; the subtree's own fix shows that this case is in scope.
