# Recorded evidence — Strengthen tapscript_c2 fuzz targets with mutation checks, deep-stack comparison, and annex witnesses

Question: Should the shrincs_verify and shared-stack fuzz targets assert rejection of mutated valid signatures, compare stack contents above 100 items, and build annexes for P2MR witnesses?

## FND-302424 — Shared-stack fuzz target skips item comparison when more than 100 items remain

- Severity: **informational** · Reviews: 3
- Full record: [FND-302424](https://shrincs.review/findings/FND-302424/)

The shared-stack fuzz target returns before its size-and-hash check when the reference main stack exceeds 100 items, leaving content, order, and truncation unverified for 101 to 1000 items. Existing tests cover that range only by chance or not at all; no spend verdict is wrong.

### What is happening

This concerns a test harness in Bitcoin Core, not SHRINCS itself. When reference execution succeeds and leaves 101 to 1000 main-stack items, the early return skips the item comparison. A script of 101 to 1000 literal-one pushes from an empty stack reaches this path: execution succeeds, the clean-stack rule rejects the extra items, and the comparison never runs.

### Why it matters

bip-tapscript-c2.md requires only that a spend ending with more than one element fail, so no rule requires item contents to match there; the harness comment at line 173 states the comparison. Compare in large_stack_item_tests.cpp, lines 97-116, has no cutoff, but deterministic cases leave at most 6 items, random_scripts (lines 162-206) exceeds 100 only by chance and cannot reach 1000. Functional cases leave at most 10 items, and vectors check only the error code. An implementation whose order or bytes diverge only at high depth escapes this target on 101..1000 results; this is a test-coverage gap, not a wrong verdict.

## FND-302462 — Fuzz target shrincs_verify lacks mutation and truncation checks on valid signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-302462](https://shrincs.review/findings/FND-302462/)

At 50004e9d, FUZZ_TARGET(shrincs_verify) calls Verify on arbitrary bytes and asserts only size bounds and determinism; it never flips, truncates or otherwise alters a valid signature or asserts rejection. The unit test samples some flips; this is an informational test-coverage gap.

### What is happening

This is test-harness coverage, not a SHRINCS verification defect. The target never copies a valid signature, flips or truncates it, or asserts that shrincs::Verify rejects the copy, so it cannot verify that single-bit changes in R, the counter, WOTS chains, FORS paths or authentication paths are rejected.

### Why it matters

Only the coverage of that target is affected. Nothing in the pinned text requires this fuzz target to run mutation checks; the BIP text (bip-0363.md, lines 3314-3315 and 3369-3376) requires a valid signature to verify, and shrincs_tests.cpp, lines 47-68, already flips sampled signature bytes and truncates valid vectors. Any verifier that computes a field incorrectly fails the 31 valid rows; the gap leaves untested only a verifier that accepts an altered signature with the same key, context and length, which would satisfy every assertion here.

## FND-302747 — Fuzz target for 0xc2 shared stacks never builds an annex, leaving P2MR annex budget untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-302747](https://shrincs.review/findings/FND-302747/)

tapscript_c2_shared_stack builds only annex-free P2MR witnesses, so it cannot test annex bytes in ExecuteTapleaf's validation-weight budget; no P2MR 0xc2 test has an annex, while Taproot 0xc2 P-521 annex budget is covered.

### What is happening

The fuzz target tapscript_c2_shared_stack never constructs an annex. MakeWitness (src/test/fuzz/tapscript_c2.cpp, lines 49-54) appends only the script and a one-byte control block; Spend builds only a witness-v2 P2MR output (lines 56-67); the reference budget reuses the annex-free witness (lines 156-160). Taproot 0xc2 annex budget is tested separately with a P-521 key (feature_p521_tapscript.py, lines 304-309), but no P2MR 0xc2 test, vector or fuzz input carries an annex, so the target cannot test annex bytes in the P2MR budget.

### Why it matters

A P2MR-only change that computes the budget after removing the annex would pass every existing P2MR test and this fuzz target, rejecting valid P2MR 0xc2 spends whose annex brings the budget to exactly zero. The interpreter currently counts the annex correctly; this is a coverage gap, not a present consensus divergence.

## FND-302699 — Shared-stack fuzz target lacks mixed 32/48/66-byte exact weight test

- Severity: **informational** · Reviews: 2
- Full record: [FND-302699](https://shrincs.review/findings/FND-302699/)

Shared-stack fuzz and validation_weight tests never assert a leaf with 32-, 48- and 66-byte keys at the exact summed charge (411 stateful, 1001 stateless) or one below. Mixed-key vectors have large slack, so coupled per-leaf charge bugs pass current tests; the interpreter charges correctly.

### What is happening

This concerns test coverage in one implementation. The shared-stack fuzz target (tapscript_c2.cpp lines 126-181) draws 32-, 48- and 66-byte items but takes the script from arbitrary remaining bytes, so mixed-key scripts are not systematic. The validation_weight unit test (tapscript_c2_tests.cpp lines 150-192) runs each key size alone. Mixed-key vectors (test-vectors.json lines 192-198) have large slack: the all-three-signature row has budget 1149 against charge 411.

### Why it matters

A verifier coupling charges across key types, such as charging every recognized check at the minimum recognized weight or caching one leaf weight, passes every existing test: homogeneous cases see one weight, and all-three-key rows have slack of 316 to 738 units. The interpreter charges each check independently and correctly, so this is an informational missing-boundary coverage defect, not a consensus failure.
