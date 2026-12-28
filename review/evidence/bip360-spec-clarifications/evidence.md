# Recorded evidence — Clarify BIP 360 unencumbered outputs, P2SH collision cost and 0xC2 leaf-version handling

Question: Should BIP 360 restate BIP 341's unencumbered-outputs rule and P2SH collision footnote, and explicitly exclude the defined 0xC2 leaf version from the 'future leaf versions must succeed' rule?

## FND-187402 — BIP 360 omits BIP 341's unencumbered-outputs sentence and P2SH collision warning

- Severity: **informational** · Reviews: 3
- Full record: [FND-187402](https://shrincs.review/findings/FND-187402/)

BIP 360 defines P2MR as a native version 2 32-byte output but omits BIP 341's explicit rule that other lengths and P2SH-wrapped outputs remain unencumbered and its 80-bit collision footnote; a 160-bit P2SH commitment gives 2^80 classical and about 2^53.3 quantum collision work.

### What is happening

This finding is about the BIP 360 specification text for P2MR, not SHRINCS itself. It is a documentation gap, not a consensus mismatch: the node applies P2MR only to native version 2 32-byte programs with no P2SH wrapper. BIP 360 leaves wrapped and other-length cases to inference from "native" and BIP 141, and omits that a 160-bit P2SH commitment gives 2^80 classical and about 2^53.3 quantum collision work, below P2MR's 128-bit target.

### Why it matters

Implementers read BIP 360 directly. P2SH-wrapped and non-32-byte version 2 programs do not follow P2MR spending rules; assuming wrapping works could accept invalid spends. Restating the exclusion and collision rationale makes the boundary explicit for a quantum-resistant construction.

## FND-192589 — BIP 360 future-leaf rule includes 0xC2; neither BIP states boundary or flag gating

- Severity: **informational** · Reviews: 3
- Full record: [FND-192589](https://shrincs.review/findings/FND-192589/)

BIP 360 L239 says future leaf versions (non-0xC0) must execute successfully, which literally includes defined 0xC2, whose execution can fail. Neither BIP 360 nor bip-tapscript-c2.md explicitly excludes 0xC2 or normatively specifies the activation flag gating.

### What is happening

Read literally, BIP 360's non-0xC0 parenthetical includes 0xC2, a defined version whose execution does not have to succeed. Neither BIP 360, BIP 360's changelog, nor bip-tapscript-c2 explicitly says 0xC2 is excluded from the future-leaf-version sentence or amends it. The 0xc2 Deployment section says TBD, says both documents are intended to activate together, and describes one hashstone deployment in the reference implementation; activation flag names and pre-activation behavior appear only in the implementation description and test-vector flags, not as normative rules in either BIP.

### Why it matters

An implementer reading BIP 360's literal final step could treat a failed 0xc2 script as an unknown future leaf version and accept it without execution, while the 0xc2 specification requires execution and failure. The pre-activation and post-activation flag gating is also left to implementation text rather than pinned in either specification.
