# Recorded evidence — Add deterministic OP_PICK/OP_ROLL error cases and ScriptExecutionData comparison to large-stack tests

Question: Should the 0xc2 tests pin errors for invalid OP_PICK/OP_ROLL indices and compare ScriptExecutionData between shared-item and vector execution?

## FND-193282 — No deterministic 0xc2 test supplies an invalid OP_PICK or OP_ROLL index

- Severity: **informational** · Reviews: 3
- Full record: [FND-193282](https://shrincs.review/findings/FND-193282/)

The functional test uses OP_PICK/OP_ROLL only with index 1; the random unit test pushes 0-7 and reaches out-of-range or over-4-byte indices only by chance via bare opcodes, never a negative index, and never pins either expected error for these opcodes.

### What is happening

This is about an implementation's test suite, not the signature scheme. No deterministic case supplies a negative OP_PICK or OP_ROLL index in a 0xc2 leaf, and the functional test supplies no out-of-range or over-four-byte index. The random unit test reaches the last two classes only by chance, never a negative index, and pins no specific error for either opcode.

### Why it matters

A regression accepting a negative index, or returning a different error for an invalid index, would pass every test.

## FND-193392 — Differential test checks no ScriptExecutionData field on success or failure

- Severity: **informational** · Reviews: 3
- Full record: [FND-193392](https://shrincs.review/findings/FND-193392/)

The differential test comparing shared-item and vector script execution checks only ScriptError and successful final-stack bytes; it never compares any ScriptExecutionData field, never builds an annex witness, and never checks the validation-weight fields after execution.

### What is happening

This is about the test file at pins[0] (lines 96-116), not the SHRINCS scheme. Compare never reads ScriptExecutionData. Reference (lines 70-80) keeps its execution data local and returns only ScriptError; on failure (lines 101-103) only the error is compared, on success (lines 105-114) only the final stack. None of the ten fields declared at pins[2] (lines 224-250) is compared after either outcome. MakeWitness (lines 50-55) never adds an annex, so annex presence and hash are never exercised. Lines 74-75 set the validation-weight fields, but their value after execution is never checked.

### Why it matters

A change to the shared-item path that alters tapleaf hash, code separator position, annex fields or remaining validation weight while leaving ScriptError and the final stack unchanged passes every differential test. The execution data that signature hashing consumes, and the budget accounting, are therefore not pinned to the vector path.
