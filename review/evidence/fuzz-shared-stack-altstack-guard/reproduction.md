# Reproduction — Count both stacks before appending the check script in the shared-stack fuzz target

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/script.h`

## Cited source locations

- `src/script/interpreter.cpp:800-806` (`OP_TOALTSTACK moves the top item to the altstack`) — FND-268025
- `src/script/interpreter.cpp:1333-1335` (`after-opcode check: stack plus altstack over MAX_STACK_SIZE fails with the stack-size error`) — FND-268025
- `src/script/script.h:49-49` (`MAX_STACK_SIZE is 1000`) — FND-268025

## Suggested fix for FND-268025

Count both stacks before appending the check, or clear the altstack
first. The guard needs room for the check's own pushes above whatever
the script left on the two stacks combined.
