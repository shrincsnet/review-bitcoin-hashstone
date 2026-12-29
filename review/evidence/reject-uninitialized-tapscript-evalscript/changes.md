# Changes and sources — Reject tapscript sigversions in the EvalScript overload without ScriptExecutionData

That overload default-constructs ScriptExecutionData. A non-empty OP_CHECKSIG* then trips assert(m_validation_weight_left_init) or reads an indeterminate value. No pinned caller triggers it, so this is latent hardening. Return a script error for tapscript sigversions.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | The overload without ScriptExecutionData now returns a script error for tapscript sigversions instead of running with uninitialized validation weight. | [FND-324169](https://shrincs.review/findings/FND-324169/) |
| `src/test/script_tests.cpp` | Added a test that calls the overload with TAPSCRIPT and TAPSCRIPT_C2 and a non-empty OP_CHECKSIG, expecting a clean failure. | [FND-324169](https://shrincs.review/findings/FND-324169/) |