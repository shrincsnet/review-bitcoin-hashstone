# Recorded evidence — Add P-521 bad-key vectors for mod-p aliasing and x = p parsing

Question: Should the P-521 vectors and tests include a key that aliases x mod p, a key with x = p, and a direct parse-rejection check for each?

## FND-340943 — P-521 bad-key rows reuse the signer's signature, so parsers that reduce mod p or skip the curve check pass

- Severity: **informational** · Reviews: 2
- Full record: [FND-340943](https://shrincs.review/findings/FND-340943/)

At bitcoin-hashstone b469e9c9 each pinned P-521 bad key is signed by the signer's key, so fails under any other point. A packed66 parser folding bits 6..1 into x mod p, or skipping the curve check, passes every unit, functional and library test; the first accepts an alias of x under x's signatures.

### What is happening

Every pinned bad key that carries a signature is signed by the signer's real key. That fails under any decoded point but the signer's, so only a parser that masks the reserved bits is caught. One that folds them into x and reduces mod p, or one that skips the curve check, passes every pinned test. The first accepts a second encoding of any key with that key's signatures.

### Why it matters

The pinned parser is correct, so the node is not affected. But a parser rewrite of either kind would ship with the tests green, and implementations checked against these vectors could do the same. This cost is argued, not run.

## FND-341490 — No P-521 vector or C++ test catches a packed66 decoder that reduces x = p to x = 0

- Severity: **informational** · Reviews: 2
- Full record: [FND-341490](https://shrincs.review/findings/FND-341490/)

Under packed66, x = p is the only out-of-range x with reserved bits zero and reduces mod p to x = 0. No row or constructible spend vector in pq_script_assets.json or p521_schnorr_vectors.json isolates x < p without dlog(P0), and p521_tests.cpp omits a direct parse check for x = p.

### What is happening

This finding is about the P-521 packed66 test vectors and C++ unit tests in Bitcoin Core, not the SHRINCS scheme itself. With reserved bits zero, `x = p` is the only out-of-range coordinate a packed66 encoding can carry, and `p mod p = 0` maps `0x01ff..ff` (entries 146-147 of `src/test/data/pq_script_assets.json`) to the exact point of the all-zero key (entries 150-151). No row in `pq_script_assets.json` or `p521_schnorr_vectors.json`—and no efficiently constructible spend vector—separates rejecting `x = p` from reducing it to `0`, yet `p521_tests.cpp` never checks `!secp521r1_ec_pubkey_parse` directly on `x = p`.

### Why it matters

The C++ library itself rejects `x = p`, so no consensus split exists today. Still, a decoder that reduces `x = p` to `0` passes every Bitcoin Core C++ test and vector file.
