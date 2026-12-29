# Recorded evidence — Document the cross-scheme threshold and OP_EQUAL cost caveats in the tapscript c2 BIP

Question: Should bip-tapscript-c2.md state that mixed-key-type thresholds can lose SHRINCS protection and that OP_EQUAL reads unequal same-length elements as far as equal ones?

## FND-311013 — The 2-of-3 example across three schemes is met by secp256k1 and P-521 signatures alone; no text says so

- Severity: **medium** · Reviews: 2
- Full record: [FND-311013](https://shrincs.review/findings/FND-311013/)

bip-tapscript-c2.md L72-76 gives one threshold script, a 2-of-3 of secp256k1, P-521 and SHRINCS. Two curve signatures with an empty SHRINCS slot meet it (vector row 190; regtest mempool and block accept), so it keeps no post-quantum protection, and the Security section gives no rule or warning.

### What is happening

A secp256k1 and a P-521 signature, with the SHRINCS signature left empty, meet the example. Row 190 of the document's test vectors is such a valid spend, and a node built from the Hashstone code accepted one in mempool and block. Both curves fall to the same quantum computer, so the example keeps no post-quantum protection. The text neither says so nor says which thresholds keep it.

### Why it matters

An author who copies the document's only example of mixing key types builds an output whose SHRINCS key adds nothing once secp256k1 and P-521 can be broken, the case the document exists for. Any 1-of-2 that accepts a curve key alone is the same.

## FND-308915 — OP_EQUAL's unkept cost is stated only for equal elements; elements differing in the last byte are read as far

- Severity: **informational** · Reviews: 3
- Full record: [FND-308915](https://shrincs.review/findings/FND-308915/)

bip-tapscript-c2.md lines 401-404 name equal elements that are not copies as the OP_EQUAL work that is not kept. Elements of equal length that differ only in the last byte are read as far (172 ns against 182 ns per 6,000-byte compare), so sharing equal elements leaves about 10 GB per block.

### What is happening

This concerns the Hashstone draft for leaf version 0xc2, not SHRINCS itself. Two separate elements of the same length that differ only in their last byte are also read in full on every OP_EQUAL. Sharing equal elements, the remedy the paragraph's wording suggests, leaves this case as it is: a 12-opcode loop making five such comparisons reads about 10 GB per block, about 70% of the stated figure.

### Why it matters

An implementer who bounds the cost another way can merge equal elements and believe the slow case is gone. In the reference implementation built from source, one such comparison of 6,000-byte elements took 172 ns, against 182 ns for equal separate elements and 59 ns for copies. With a byte-by-byte comparison, most of the several seconds per block remain.
