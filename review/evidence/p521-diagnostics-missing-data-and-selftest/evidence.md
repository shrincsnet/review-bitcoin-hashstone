# Recorded evidence — Report accurate P-521 failure causes and log the self-test abort

Question: Should P-521 verification report missing precomputed data separately from a bad hash type, and log a self-test failure before aborting?

## FND-194609 — Signer blames P-521 hash type when precomputed data is unready

- Severity: **low** · Reviews: 3
- Full record: [FND-194609](https://shrincs.review/findings/FND-194609/)

When another input's coin is missing or spent, SignTransaction verifies a leaf-0xc2 P-521 Taproot input with unready PrecomputedTransactionData under MissingDataBehavior::FAIL; CheckP521Signature returns P521_SIG_HASHTYPE and signrawtransactionwithkey reports Invalid P-521 signature hash type.

### What is happening

This is an implementation issue in the signing path. With one input's coin missing or spent and another Taproot input holding a script-path witness for leaf version 0xc2 with a P-521 key, neither ready field is set. ProduceSignature preserves that witness when it cannot sign it (signer source, lines 550-553 and 805-810), so the final VerifyScript reaches CheckP521Signature with missing data and reports an invalid hash type.

### Why it matters

An RPC caller using signrawtransactionwithkey receives a misleading error for that input. SignTransaction stores the error string in input_errors (signer source, lines 1084-1085), which the RPC result reports as the input's error (RPC source, lines 761, 773, and 816). The transaction remains incomplete, but the response blames the hash type instead of missing transaction data.

## FND-196019 — P-521 self-test abort under -daemon writes only to stderr and leaves no debug.log line

- Severity: **informational** · Reviews: 3
- Full record: [FND-196019](https://shrincs.review/findings/FND-196019/)

At bitcoin-hashstone/bitcoin b469e9c9, P521Verify runs secp521r1_selftest once; on failure the library callback prints to stderr and aborts. P521Selftest and VerifyP521Signature log nothing, no SIGABRT handler exists, and -daemon redirects stderr to /dev/null, so debug.log has no record.

### What is happening

src/bitcoind.cpp, lines 208-212: with -daemon, main calls fork_daemon(1, 0), and lines 93-108 redirect standard input, output and error to /dev/null in the child. src/script/p521.cpp and src/script/interpreter.cpp, lines 1818-1821, write nothing to debug.log on this path, src/init.cpp, lines 929-938 registers no SIGABRT handler, and the callback calls abort directly. When the first P-521 signature check fails its selftest, the node exits with no line in debug.log.

### Why it matters

No signature can be accepted wrongly and no key is exposed; the effect is diagnostic. A node started with -daemon stops on its first P-521 spend and leaves no recorded cause, so an operator cannot tell a miscompiled P-521 library from another crash. A service manager that discards stderr has the same result.
