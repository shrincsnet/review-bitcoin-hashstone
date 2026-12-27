# Changes and sources — Report accurate P-521 failure causes and log the self-test abort

When precomputed data is not ready, CheckP521Signature reports P521_SIG_HASHTYPE, so signrawtransactionwithkey says the hash type is invalid when the real cause is a missing coin. Separately, a P-521 self-test failure aborts with output only on stderr, which is lost under -daemon. Fix both so operators see the real cause.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/p521.cpp` | Log through the node logger before the one-time P-521 self-test, so a failure that aborts the process still leaves a debug.log line. | [FND-196019](https://shrincs.review/findings/FND-196019/) |