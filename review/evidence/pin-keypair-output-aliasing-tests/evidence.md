# Recorded evidence — Add tests for secp521r1 keypair getters with aliased output buffers

Question: Should secp521r1 tests cover keypair_sec and keypair_pub when the output buffer overlaps the keypair?

## FND-390416 — No hashstone r2 test calls keypair_sec or keypair_pub with an output overlapping the keypair

- Severity: **informational** · Reviews: 4
- Full record: [FND-390416](https://shrincs.review/findings/FND-390416/)

At bitcoin-hashstone ef3f2097 no test calls secp521r1_keypair_sec or secp521r1_keypair_pub with an output overlapping the keypair: every test, harness, benchmark and tool call passes a separate local object. The clear-before-copy order recorded in FND-333773 is therefore unpinned.

### What is happening

This finding is not about SHRINCS itself. No test in the pinned tree passes an output that overlaps the keypair to either getter. Every call site uses a separate local object: in src/secp521r1/p521/src/test_verify.c the getters are called at lines 557, 635, 636, 848, 1082, 1086, 1091, 1313 and 1314, and through a function pointer with a null keypair at 1169. src/test/p521_tests.cpp, tests.c, tests_exhaustive.c and the Python tests call neither getter; the constant-time harness, the exhaustive-order harness, a timing tool and a benchmark do, each with a separate output too.

### Why it matters

With separate buffers the clearing order is invisible, so a change that restored clear-first on both getters would keep every test result the same. The overlap result described in the earlier finding on these getters is unpinned. The gap is informational.
