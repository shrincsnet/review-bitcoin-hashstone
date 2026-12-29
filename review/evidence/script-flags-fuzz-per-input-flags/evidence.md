# Recorded evidence — Use per-input flag copies in the script_flags fuzzer

Question: Should the script_flags fuzzer mutate a per-input copy of verify_flags and continue instead of returning early on multi-input transactions?

## FND-294009 — script_flags fuzzer mutates verify_flags in place across inputs, making later checks vacuous or skipped

- Severity: **informational** · Reviews: 4
- Full record: [FND-294009](https://shrincs.review/findings/FND-294009/)

In src/test/fuzz/script_flags.cpp (L57-78), verify_flags is mutated in place inside the tx.vin loop and L71 returns early. On multi-input transactions, same-outcome later inputs compare identical flags (making L77 vacuous) and L71 skips all remaining inputs.

### What is happening

This finding is about Bitcoin Core's `script_flags` fuzz target in `bitcoin-hashstone/bitcoin` (inherited unmodified from upstream Bitcoin Core), not about SHRINCS itself. `verify_flags` is deserialized once (lines 34 to 35) and mutated in place inside the loop (lines 66 to 70), followed by an early `return` at line 71 on invalid combinations. On multi-input transactions, later inputs run under earlier mutated flags instead of the original `verify_flags`. When consecutive inputs have the same pass or fail result, repeating `&= ~fuzzed_flags` or `|= fuzzed_flags` is a bitwise no-op, so line 74 calls `VerifyScript` with the same flags as line 62.

### Why it matters

Yes, as a fuzz-harness defect. Identical flags make `assert(ret_fuzzed == ret)` at line 77 vacuous on consecutive same-outcome inputs, and line 71 skips all remaining inputs. Production consensus and mempool validation are unaffected.
