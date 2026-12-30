# Reproduction — Print flags value in random-flag transaction test failure message

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/transaction_tests.cpp`

## Cited source locations

- `src/test/transaction_tests.cpp:316-328` — FND-338479
- `src/test/transaction_tests.cpp:225-236` — FND-338479
- `src/test/transaction_tests.cpp:131-140` — FND-338479
- `src/script/interpreter.h:149-168` — FND-338479
- `src/script/interpreter.cpp:2431-2461` — FND-338479

## Suggested fix for FND-338479

Print the integer flags value passed to CheckTxScripts, as line 235 does, instead of the map entry name.
