# Reproduction — Use std::move for stack items and cached hash results in the script interpreter

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`

## Cited source locations

- `src/script/interpreter.cpp:828-993` — FND-288379
- `src/script/interpreter.cpp:475-527` (`SharedStackItem`) — FND-288379
- `src/script/interpreter.cpp:2063-2066` — FND-288379
- `src/script/interpreter.cpp:447-527` — FND-297885
- `src/script/interpreter.cpp:1145-1157` — FND-297885
- `src/script/interpreter.cpp:2063-2067` — FND-297885
- `src/script/script.h:34` — FND-297885
- `bip-tapscript-c2.md:257-275` — FND-297885

## Suggested fix for FND-288379

Add std::move at each of the ten push or insert calls, and move out of the stack slots before the erase in OP_2ROT and OP_ROLL. The control shows the fixed bodies yield identical stacks at the counted minimum; the existing random-script tests cover the semantics.

## Suggested fix for FND-297885

Pass the local result to the push with std::move at line 1156, as the evaluator already does when it pushes an rvalue. As-written and move-fixed models produce identical result bytes and stacks; existing tests cover semantics, and the change removes one allocation per cached hit.
