# Recorded evidence — Harden 0xc2 test vectors: stack order, SIGHASH_SINGLE key mix, and entry 35 description

Question: Should the shared 0xc2/P2MR vectors be extended so that skipped stack moves and cached SIGHASH_SINGLE state fail, and should entry 35 be described accurately?

## FND-317057 — Five 0xc2 stack vectors still pass when the elements stay in place

- Severity: **informational** · Reviews: 2
- Full record: [FND-317057](https://shrincs.review/findings/FND-317057/)

The five 0xc2 moves leave 01 after the drops. Skipping the moves leaves a different element, but its 600 bytes also count as true. Both vector sets accept both results. Using 600 zero bytes makes each test check the order.

### What is happening

This concerns Hashstone's tapscript vectors, outside SHRINCS itself. Five scripts move a 600-byte element and drop items until only 01 remains. If the elements stay in place, the same drops leave the 600-byte element instead. Both count as true.

### Why it matters

An implementer can pass every example of these five moves while leaving large elements in the wrong position. A later opcode could then read the wrong item.

## FND-328314 — No P2MR 0xc2 leaf mixes three key types under SIGHASH_SINGLE

- Severity: **informational** · Reviews: 2
- Full record: [FND-328314](https://shrincs.review/findings/FND-328314/)

At hashstone PR 7 and bips PR 4, all 16 P2MR c2 vectors and 11 node rows use SIGHASH_DEFAULT; the only three-key P2MR rows, 195-196, carry default-type signatures. No shared vector or 0xc2/P2MR functional case has two SIGHASH_SINGLE checks, so caching the first SINGLE message or key_version passes.

### What is happening

This is about the Bitcoin test suite and shared vectors, not SHRINCS itself. No cited P2MR 0xc2 leaf with 32-, 48- and 66-byte keys uses SIGHASH_SINGLE; no P2MR vector row uses it, and every SIGHASH_SINGLE row is a single-check P2TR leaf. Functional tests use SIGHASH_SINGLE only with one key per leaf.

### Why it matters

A verifier that caches the first SIGHASH_SINGLE message or key_version for later checks in one leaf would pass every cited test and vector, because none runs two SIGHASH_SINGLE checks. It would reject a valid P2MR 0xc2 leaf whose secp256k1, SHRINCS and P-521 checks each sign the same output under their own key_version. That combination is untested.

## FND-326324 — The stateful indicator vector says verified but stops at the size check

- Severity: **informational** · Reviews: 3
- Full record: [FND-326324](https://shrincs.review/findings/FND-326324/)

Entry 35 in both Hashstone vector files describes verification after the 160 charge. Its 100-byte signature fails step 6 before the verifier runs. Entry 14 uses the same script and reaches step 8. The expected errors are correct.

### What is happening

This concerns the Hashstone test descriptions. Entry 35 in both test-vectors.json and pq_script_assets.json describes the stateful signature as verified after the 160 charge. Its 100 bytes fail the length check. The interpreter never computes the signature message.

### Why it matters

A developer choosing this example to test SHRINCS verification would exercise only the checks leading up to it. Entry 14 reaches verification with the same script. Both expected errors are correct.
