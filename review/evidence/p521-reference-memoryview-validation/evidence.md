# Recorded evidence — Reject non-byte memoryviews in P-521 Python reference code

Question: Should the P-521 Python reference implementations validate or normalize byte-string inputs so that wide or multi-dimensional memoryviews cannot bypass length checks?

## FND-299767 — P-521 Python reference uses len() element count while hashing and decoding full memoryview bytes

- Severity: **low** · Reviews: 3
- Full record: [FND-299767](https://shrincs.review/findings/FND-299767/)

In bitcoin-hashstone p521.py and bip-p521-schnorr/reference.py, len() counts memoryview elements while bytes concatenation and int.from_bytes consume all nbytes: wide or 2D views bypass 66B/32B length checks, misframe SHAKE256 transcripts, and yield non-interoperable signatures.

### What is happening

This concerns the P-521 Schnorr Python reference and test helper, not SHRINCS. Python does not enforce type annotations at runtime. For a memory view with multi-byte items or two dimensions, Python's length call counts top-level items while byte concatenation and integer decoding consume all underlying bytes. Signing a 32-byte message viewed as eight four-byte integers passes the internal self-check yet returns a signature that canonical verifiers reject, and 264-byte secret-key views bypass the 66-byte check.

### Why it matters

Low-severity defensive-validation and edge-case non-interoperability defect: all checks hold for plain byte strings and byte arrays, directly constructed key and randomness arguments in inspected callers use plain byte strings, and the C++ consensus verifier never calls Python. The demonstrated cases involve memory views whose element count differs from byte length.
