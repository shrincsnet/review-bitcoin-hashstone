# Reproduction — Reject non-byte memoryviews in P-521 Python reference code

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/p521_input_validation_tests.py`
- `test/functional/test_framework/p521.py`

## Cited source locations

- `test/functional/test_framework/p521.py:65-66` (`int_from_bytes reads all raw bytes of a buffer via int.from_bytes(b, 'big')`) — FND-299767
- `test/functional/test_framework/p521.py:98-140` (`frame, expand, pubkey_gen, and sign use len() element count while concatenating or decoding full mem`) — FND-299767
- `bip-p521-schnorr/reference.py:61-62` (`int_from_bytes wrapper over int.from_bytes(b, 'big')`) — FND-299767
- `bip-p521-schnorr/reference.py:94-136` (`reference frame, expand, pubkey_gen, and sign use len() element count`) — FND-299767
- `bip-p521-schnorr.md:53-86` (`Byte-length framing u64(len(x)) || x and 66B/32B input requirements`) — FND-299767
- `bip-p521-schnorr.md:137-137` (`Framing invariant that no two distinct (tag, parts) inputs share a transcript`) — FND-299767
- `src/script/p521.cpp:23-33` (`P521Verify C++ consensus wrapper over 66B pubkey, 132B sig, and 32B msg`) — FND-299767

## Suggested fix for FND-299767

Validate or normalize byte-string inputs before measuring length, framing, or decoding integers: either require plain byte strings or byte arrays, or reject memory views that are not one-dimensional single-byte views and convert accepted views to plain bytes once at entry.
