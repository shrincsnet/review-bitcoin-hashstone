# Reproduction — Use per-input flag copies in the script_flags fuzzer

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/fuzz/script_flags.cpp`

## Cited source locations

- `src/test/fuzz/script_flags.cpp:34-78` (`FUZZ_TARGET(script_flags): in-place verify_flags mutation (L66-70) and early return (L71) inside tx.`) — FND-294009
- `src/script/interpreter.h:42-46` (`script_verify_flags soft-fork subset contract`) — FND-294009

## Suggested fix for FND-294009

Mutate a per-input local copy (`script_verify_flags fuzzed_verify_flags = verify_flags;`), pass it to lines 71 and 74, and use `continue` instead of `return` at line 71.
