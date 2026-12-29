# Recorded evidence — Document and assert an even leaf_version in ComputeTapleafHash

Question: Should ComputeTapleafHash require an even leaf_version, matching TaprootBuilder::Add?

## FND-330327 — ComputeTapleafHash omits an even-version guard and header note, hashing odd control bytes verbatim

- Severity: **low** · Reviews: 3
- Full record: [FND-330327](https://shrincs.review/findings/FND-330327/)

ComputeTapleafHash writes leaf_version verbatim into HASHER_TAPLEAF with no even-version assert or header note. Current callers mask control[0] & 0xfe or pass even values, so no path fails today, but a direct caller passing an odd P2MR control byte gets a mismatched hash.

### What is happening

This is about the bitcoin-hashstone/bitcoin implementation, not the SHRINCS scheme. ComputeTapleafHash at src/script/interpreter.cpp, lines 2070-2073 writes leaf_version verbatim into HASHER_TAPLEAF without masking by TAPROOT_LEAF_MASK or asserting that bit 0 is clear, and its header comment omits an even-version precondition note unlike its neighbours on lines 418-426. All current in-tree callers pass even versions or apply TAPROOT_LEAF_MASK, so no consensus or wallet path fails today.

### Why it matters

No existing consensus, policy, or wallet path breaks today. Because every valid P2MR control block begins with an odd byte (such as 0xc3 for leaf 0xc2), a direct or future caller passing control[0] unmasked silently obtains a mismatched tapleaf hash that cannot be spent under consensus.
