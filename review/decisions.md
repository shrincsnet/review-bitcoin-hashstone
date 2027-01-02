# Proposal & Decision Index — `bitcoin-hashstone/bitcoin`

| Bucket | Slug | Severity | Findings | Title / Question | Rationale |
| --- | --- | --- | --- | --- | --- |
| `draft_pr` | `harden-hashstone-vector-compare` | low | FND-394580, FND-400398 | Validate flags type and stray error fields in hashstone vector compare | Both findings affect the same small interop tooling path in contrib/hashstone-vectors and are simple, testable fixes, so they are consolidated into one PR. |
| `draft_pr` | `waystone-helper-bytes-check` | low | FND-397300 | Add bytes type check to waystone taproot_tree_helper | This is a small, unambiguous documentation and code-snippet edit with a clear fix. |
| `draft_pr` | `pin-keypair-output-aliasing-tests` | informational | FND-390416 | Add tests for secp521r1 keypair getters with aliased output buffers | This is a self-contained test-only addition with an unambiguous expected result. |
| `decision_issue` | `hashstone-witness-memory-bounds` | medium | FND-393577 | Decide how to bring witness verification memory within the specified per-thread bounds | The fix touches consensus-critical interpreter architecture and the spec's stated limits, so upstream must choose between the refactor and revising the bounds before any code is written. |
