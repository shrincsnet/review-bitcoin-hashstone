# Recorded evidence — Extend 0xc2 functional tests for CHECKMULTISIGVERIFY, MINIMALIF and SEC1 P-521 keys

Question: Should the functional tests exercise OP_CHECKMULTISIGVERIFY, OP_NOTIF with large non-minimal arguments, and 67- and 133-byte SEC1 P-521 keys?

## FND-186986 — 0xc2 tests omit OP_CHECKMULTISIGVERIFY and large non-minimal OP_IF/OP_NOTIF arguments

- Severity: **informational** · Reviews: 3
- Full record: [FND-186986](https://shrincs.review/findings/FND-186986/)

feature_tapscript_c2.py defines ERR_MULTISIG and ERR_MINIMALIF for 0xc2 but executes only OP_CHECKMULTISIG and OP_IF with the one-byte argument 0x02. OP_CHECKMULTISIGVERIFY, OP_NOTIF and non-minimal 521- or 6,000-byte arguments are untested.

### What is happening

This is about the 0xc2 functional test in the Bitcoin Core pull request, not SHRINCS itself. test/functional/feature_tapscript_c2.py, lines 105-106, names those errors, but lines 308 and 466 run only OP_CHECKMULTISIG and lines 309 and 467 run only OP_IF with the one-byte argument 0x02. The file never uses OP_CHECKMULTISIGVERIFY or OP_NOTIF, and never passes an argument longer than one byte to OP_IF or OP_NOTIF.

### Why it matters

The code enforces both rules today. A change limiting the rejection to OP_CHECKMULTISIG or OP_IF, or dropping the longer-than-one-byte branch of the minimal-if check, would pass the functional test and its committed vectors, leaving the 6,000-byte case untested.

## FND-187816 — feature_p521_tapscript.py does not test 67-byte or 133-byte SEC1 P-521 keys

- Severity: **informational** · Reviews: 3
- Full record: [FND-187816](https://shrincs.review/findings/FND-187816/)

At b469e9c9, feature_p521_tapscript.py builds only 66-byte keys and its only 133 is a signature length; no node test sends a 67- or 133-byte SEC1 P-521 key through the 0xc2 dispatch or relay policy. The four specification rows for these lengths are not replayed, so those branches are unpinned.

### What is happening

This concerns the implementation's test suite, not the scheme. feature_p521_tapscript.py never constructs a 67-byte or 133-byte key: every key is 66 bytes, and the only 133 is a signature length. No node test sends either length through the 0xc2 opcode dispatch; the P-521 unit test, lines 109-114, calls the verifier directly with a 67-byte key, and the shared script fixture lacks them. An interpreter change, lines 378-421, treating 67 or 133 bytes as P-521 or rejecting them would pass every node test.

### Why it matters

bip-tapscript-c2/test-vectors.json, lines 149-151 and 200, has four rows for these lengths, including the 133-byte key and empty-signature case, but no node test replays it. Block acceptance and relay discouragement stay unpinned.
