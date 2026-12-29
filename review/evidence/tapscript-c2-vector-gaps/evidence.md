# Recorded evidence — Add 0xc2 vectors for untaken OP_IF, x = p secp256k1 key and exact mixed-key weight, and name the OP_VERIFY timing item

Question: Should the 0xc2 vectors and unit tests cover an untaken-branch 48-byte SHRINCS check, an empty signature with a secp256k1 key at x = p, and exact mixed-key validation-weight boundaries, and should the OP_VERIFY timing row name its item?

## FND-325051 — No 0xc2 vector or test skips a 48-byte SHRINCS check in an untaken OP_IF branch

- Severity: **informational** · Reviews: 3
- Full record: [FND-325051](https://shrincs.review/findings/FND-325051/)

At b469e9c9, neither 0xc2 vector file nor the functional and unit tests put a 48-byte SHRINCS key OP_CHECKSIG in an unexecuted OP_IF branch. A validator that charges 750 or verifies it before execution passes every stored test while wrongly rejecting valid spends.

### What is happening

This concerns test coverage in the node and its vectors, not SHRINCS itself. Between the two vector files, the only conditional scripts are a minimal-argument OP_IF test and two unexecuted large pushes. None has a signature opcode in any conditional region, and the deterministic tests add no 48-byte SHRINCS check in a dead branch.

### Why it matters

A validator that charges 750 for a dead stateless check, or verifies it eagerly, passes every stored case. The first rejects a valid spend whose executed checks leave less than 750; the second rejects a valid spend with an invalid signature in the dead branch. The pinned interpreter itself is correct.

## FND-317570 — The 0xc2 vectors omit an empty signature with a secp256k1 key at x = p

- Severity: **informational** · Reviews: 3
- Full record: [FND-317570](https://shrincs.review/findings/FND-317570/)

The 0xc2 spends test an empty signature with an out-of-range P-521 key. None supplies the corresponding 32-byte secp256k1 key. Checking that key before handling the empty signature would reject a valid spend.

### What is happening

This concerns the Hashstone spend vectors, outside SHRINCS itself. Lines 123-124 of test-vectors.json give a P-521 key at the field size an empty signature and a nonempty one. No spend supplies the corresponding 32-byte secp256k1 key.

### Why it matters

A reader who rejects out-of-range secp256k1 keys when selecting the key type could pass these examples and still reject a valid script. With an empty signature, OP_NOT after OP_CHECKSIG must turn the empty vector into true.

## FND-302699 — Shared-stack fuzz target lacks mixed 32/48/66-byte exact weight test

- Severity: **informational** · Reviews: 2
- Full record: [FND-302699](https://shrincs.review/findings/FND-302699/)

Shared-stack fuzz and validation_weight tests never assert a leaf with 32-, 48- and 66-byte keys at the exact summed charge (411 stateful, 1001 stateless) or one below. Mixed-key vectors have large slack, so coupled per-leaf charge bugs pass current tests; the interpreter charges correctly.

### What is happening

This concerns test coverage in one implementation. The shared-stack fuzz target (tapscript_c2.cpp lines 126-181) draws 32-, 48- and 66-byte items but takes the script from arbitrary remaining bytes, so mixed-key scripts are not systematic. The validation_weight unit test (tapscript_c2_tests.cpp lines 150-192) runs each key size alone. Mixed-key vectors (test-vectors.json lines 192-198) have large slack: the all-three-signature row has budget 1149 against charge 411.

### Why it matters

A verifier coupling charges across key types, such as charging every recognized check at the minimum recognized weight or caching one leaf weight, passes every existing test: homogeneous cases see one weight, and all-three-key rows have slack of 316 to 738 units. The interpreter charges each check independently and correctly, so this is an informational missing-boundary coverage defect, not a consensus failure.

## FND-319861 — The naive OP_VERIFY timing row (4.2 s) depends on where the item's first nonzero byte is, which the row omits

- Severity: **informational** · Reviews: 2
- Full record: [FND-319861](https://shrincs.review/findings/FND-319861/)

The leaf 0xc2 timing table gives 4.2 s naive for OP_VERIFY on 6,000-byte elements but not the item. The truth test stops at the first nonzero byte: in Core's interpreter without sharing, a block of OP_DUP OP_VERIFY took 6.2-6.7 s for zeros then 0x01 and 0.37-0.40 s for a 0x5a item.

### What is happening

A truth test can stop at the first nonzero byte, and Bitcoin Core's does, so the naive cost of OP_VERIFY
depends on where that byte is. On one machine, a block of OP_DUP OP_VERIFY in Core's interpreter, without
sharing, took about 6.2 to 6.7 seconds when the item was 5,999 zero bytes and then 0x01, and about 0.4
seconds when its first byte was nonzero. The 4.2 figure needs an item whose first
nonzero byte lies far into it, and the row does not say so.

### Why it matters

The table is the draft's measured case for the behaviours it asks of implementations. An implementer who
checks this row with an ordinary true item sees a cost about sixteen times below the worst case, and could
decide that keeping each element's truth value is not needed.
