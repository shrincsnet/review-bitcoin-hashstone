# Recorded evidence — Add cross-key-type, zero-half, annex+codeseparator and P2MR malformed-key P-521 vectors

Question: Should pq_script_assets.json cover cross-type key/signature pairs, zero r/s halves at an exhausted budget, annex with OP_CODESEPARATOR, and malformed P-521 keys in P2MR leaves?

## FND-269893 — pq_script_assets.json omits cross-key-type failure vectors between SHRINCS and P-521 keys

- Severity: **informational** · Reviews: 3
- Full record: [FND-269893](https://shrincs.review/findings/FND-269893/)

pq_script_assets.json (168 entries) pairs BIP340 signatures with 48- and 66-byte keys (entries 34, 138) and a SHRINCS signature with a 32-byte key (entry 33), but no entry pairs a 48-byte key with a 132/133-byte P-521 signature or a 66-byte key with a stateful or stateless SHRINCS signature.

### What is happening

This is a test-coverage gap in Bitcoin script test data for leaf version 0xc2, not a SHRINCS defect. src/test/data/pq_script_assets.json (168 entries) pairs BIP340 signatures with 48- and 66-byte keys (entries 34, 138) and a SHRINCS signature with a 32-byte key (entry 33), but never a 48-byte key with a 132- or 133-byte P-521 signature or a 66-byte key with a stateful or stateless SHRINCS signature. bip-tapscript-c2/test-vectors.json and the functional tests (feature_tapscript_c2.py, feature_p521_tapscript.py) show the same three pairs only.

### Why it matters

Yes, at informational severity. The implementation is correct: key length selects the scheme, and both inputs fail at the size step (interpreter.cpp lines 1889, 1913-1914). But an implementation sharing one accepted-length set across both post-quantum key types passes every vector while failing these inputs at the wrong step or error.

## FND-287332 — P-521 vectors omit zero halves and an invalid signature at an exhausted budget

- Severity: **informational** · Reviews: 3
- Full record: [FND-287332](https://shrincs.review/findings/FND-287332/)

The shared P-521 vectors have no signature with an all-zero r or s half, and every invalid P-521 signature row leaves at least 86 units after the 201 charge. A P-521 verifier that checks r, s or the signature before charging passes all 168 rows and the P-521 functional tests.

### What is happening

This is about the shared script vectors, not the scheme. src/test/data/pq_script_assets.json, lines 6812-6895, has an altered s, a 131-byte signature and a 134-byte signature, but no 132-byte signature with r or s half all zero. Every invalid P-521 signature row leaves at least 86 units after the 201 charge; the rows whose non-empty charges reach 0 or -1 carry valid signatures. A P-521 branch that rejects zero halves or verifies before charging passes every row.

### Why it matters

The implementation charges first and treats neither zero half as a range failure, so current spends are judged correctly. Another implementation could make the P-521 branch reject r=0 or s=0 before charging, pass all shared vectors, and report a signature error where the rule and reference report exhausted weight.

## FND-287204 — Leaf 0xc2 P-521 vectors never combine a 0x50 annex with an executed OP_CODESEPARATOR

- Severity: **informational** · Reviews: 3
- Full record: [FND-287204](https://shrincs.review/findings/FND-287204/)

All 168 pq_script_assets.json rows keep a 0x50 annex and an executed OP_CODESEPARATOR apart: the four OP_CODESEPARATOR rows (19, 20, 153, 154) are annex-free and P-521 annex rows 161-165 execute none. The sighash commits to both (interpreter.cpp L1652-1683); no row pins the combination.

### What is happening

`pq_script_assets.json` (168 rows) tests the two only separately: rows 19, 20,
153 and 154 execute OP_CODESEPARATOR and are annex-free; rows 161-165 carry
annexes and execute no OP_CODESEPARATOR. The P-521 functional test splits the
same way. No row combines both.

### Why it matters

The interpreter commits to both, so nothing is wrong today; but an
implementation mishandling either input when the other is present passes every
vector and test.

## FND-291900 — pq_script_assets.json tests malformed P-521 keys only in P2TR rows, not a P2MR leaf

- Severity: **informational** · Reviews: 3
- Full record: [FND-291900](https://shrincs.review/findings/FND-291900/)

All nine rows testing malformed or boundary P-521 keys (reserved bit, x=p, no point, x=0, -P) are witness v1 P2TR rows 144-152. The 11 P2MR leaf-0xc2 rows push only the valid keys 7G and 8G (rows 106-110) or no 66-byte key, so no P2MR row uses the packed66 decoder on them.

### What is happening

This finding is about the hashstone Bitcoin test data, not SHRINCS itself. Every row using a malformed or boundary P-521 key is a witness v1 P2TR spend: zero-based rows 144-152 cover a reserved bit set, x = p, an x with no point, x = 0 and the negated point -P. The eleven P2MR rows with leaf version 0xc2 (rows 100-110) push no P-521 key except two valid keys, 7G and 8G. No P2MR leaf 0xc2 row uses the packed66 decoder on those five classes.

### Why it matters

An implementation that parsed P-521 keys differently only for P2MR spends or witness v2 outputs would pass every row. The shipped interpreter routes both through the same leaf executor and verifier, so no consensus defect is claimed; the gap is in the vectors.
