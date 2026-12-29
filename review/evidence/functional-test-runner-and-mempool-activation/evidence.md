# Recorded evidence — Fix skipped-test crash in test_runner and extend mempool activation test to Taproot 0xc2

Question: Should test_runner.py tolerate a missing skip line at ERROR log level, and should mempool_hashstone_activation.py cover Taproot 0xc2 spends and mempool residency across activation?

## FND-307311 — Hashstone functional test runner crashes on skipped tests at error log level

- Severity: **low** · Reviews: 3
- Full record: [FND-307311](https://shrincs.review/findings/FND-307311/)

test/functional/test_runner.py:839 calls re.search(r"Test Skipped: (.*)", stdout).group(1).strip() with no None guard; passing --loglevel=ERROR suppresses the WARNING-level skip line on stdout while the child still exits 77, raising AttributeError.

### What is happening

Whenever a child test exits with `TEST_EXIT_SKIPPED` (`77`) without printing `"Test Skipped: ..."` to stdout, `re.search()` returns `None` and line 839 raises an unhandled `AttributeError`, aborting remaining queued tests. At the same commit, the companion test framework configures its `sys.stdout` handler from `--loglevel` (accepting `ERROR` and `CRITICAL`), logs `"Test Skipped: %s"` at `WARNING` level, and still exits `77` in `shutdown()`, so passing `--loglevel=ERROR` or `--loglevel=CRITICAL` triggers the crash whenever any test skips.

### Why it matters

Low severity: confined to the functional test runner rather than node consensus or RPC logic, but crashes suite execution whenever a child test exits 77 without the warning line on stdout (including under documented CLI logging flags).

## FND-319698 — The mempool activation test omits Taproot 0xc2 spends and clears the mempool before activation

- Severity: **informational** · Reviews: 3
- Full record: [FND-319698](https://shrincs.review/findings/FND-319698/)

In test/functional/mempool_hashstone_activation.py, run_test funds only witness v2 P2MR outputs (no witness v1 Taproot 0xc2 outputs) and mines early at H - 3 (leaving utxos[3] unused and the mempool empty across H - 2 -> H - 1 -> H), leaving boundary Taproot 0xc2 policy and residency untested.

### What is happening

This concerns the Hashstone node's `mempool_hashstone_activation.py` test, not SHRINCS. First, `run_test` (lines 88-92) funds only witness v2 `OP_2` P2MR outputs and zero witness v1 `OP_1` Taproot `0xc2` outputs, so pre-activation default-policy checks exit at the witness v2 gate before `ExecuteTapleaf`. Second, `early` is mined immediately at `H - 3` (lines 113-116, leaving `utxos[3]` unused), emptying the mempool before `H - 2`, `H - 1`, and `H`.

### Why it matters

The C++ checks are sound, so this is informational. Still, no test checks Taproot `0xc2` mempool policy across `H - 2` and `H - 1` or pre-activation refusal of a valid Taproot `0xc2` spend (an off-by-one height check on `SCRIPT_VERIFY_TAPSCRIPT_C2` at `tip == H - 2` passes the entire suite), nor cross-activation residency into block `H`.
