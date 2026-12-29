# Recorded evidence — Reject tapscript sigversions in the EvalScript overload without ScriptExecutionData

Question: Should the six-argument EvalScript overload refuse TAPSCRIPT_C2 and other tapscript sigversions instead of running with uninitialized validation weight?

## FND-324169 — Six-argument EvalScript accepts 0xc2 with uninitialized validation weight

- Severity: **low** · Reviews: 2
- Full record: [FND-324169](https://shrincs.review/findings/FND-324169/)

No pinned caller invokes EvalScript on 0xc2 uninitialized, but the six-argument EvalScript overload (interpreter.cpp L1358-1362) accepts TAPSCRIPT_C2 and default-constructs ScriptExecutionData; a non-empty OP_CHECKSIG* hits assert(m_validation_weight_left_init) L392 or reads an indeterminate value.

### What is happening

This is about the Bitcoin script interpreter, not SHRINCS itself. The overload without ScriptExecutionData at lines 1358-1362 accepts SigVersion::TAPSCRIPT_C2. A 0xc2 leaf with a non-empty OP_CHECKSIG check reaches the assertion at line 392 with the initialization flag false and aborts; with assertions disabled, the decrement at line 393 reads an indeterminate int64_t and signature hashing reads uninitialized tapleaf state. Every caller in the tree passes BASE, and the one 0xc2 test uses the overload with ScriptExecutionData and initializes both fields (src/test/large_stack_item_tests.cpp lines 70-78).

### Why it matters

Direct users of the public EvalScript overload, such as tests, tools, or future call paths, who pass TAPSCRIPT_C2 get a process abort in assertion-enabled builds and indeterminate behaviour otherwise instead of a script error. Current node, wallet, PSBT, signing and benchmark callers pass BASE or go through VerifyScript, so consensus and fee estimation do not reach this path today.
