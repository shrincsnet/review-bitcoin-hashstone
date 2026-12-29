# Changes and sources — Use per-input flag copies in the script_flags fuzzer

verify_flags is mutated in place inside the vin loop, and an early return skips the remaining inputs. Later comparisons become vacuous or are skipped. Use a local copy per input and continue.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/fuzz/script_flags.cpp` | Mutate a per-input copy of the verify flags and skip (not abort) on invalid combinations, so every input is checked against the original flags and its own mutation. | [FND-294009](https://shrincs.review/findings/FND-294009/) |