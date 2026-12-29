# Recorded evidence — Fix temp dir collisions, CSV newlines, and ENOSPC cleanup in functional test runner

Question: Should test/functional/test_runner.py create unique temp directories, write CSV results with newline control, and clean up outstanding child processes on the ENOSPC early exit?

## FND-308255 — Functional test runner CSV writer emits extra CR under Windows translation

- Severity: **low** · Reviews: 2
- Full record: [FND-308255](https://shrincs.review/findings/FND-308255/)

In test/functional/test_runner.py:757-765, write_results() opens its output with default text-mode newline handling and passes it to csv.writer(), turning CRLF terminators into CRCRLF on platforms translating LF to CRLF.

### What is happening

Python's `csv.writer` uses `\r\n` as its default record terminator and documents that file objects should be opened with `newline=""`. With default `newline=None`, a text stream that translates `\n` to `\r\n` (such as on native Windows Python) serializes every record ending as `\r\r\n`. Downstream CSV consumers recognizing CR and CRLF as separate newline sequences (including Python's `csv.reader`) can interpret the resulting file as containing extra empty records.

### Why it matters

Low severity: an edge-case producer-consumer interoperability defect confined to optional functional-test CSV reporting, with no effect on test verdicts, consensus validation, or cryptographic properties. Native Windows execution and CI exposure are not independently established from this excerpt.

## FND-308286 — Functional test runner can abort on colliding temporary directory names

- Severity: **low** · Reviews: 2
- Full record: [FND-308286](https://shrincs.review/findings/FND-308286/)

In test/functional/test_runner.py:446-483, main() builds tmpdir from a second-resolution local timestamp with no uniqueness discriminator and calls os.makedirs(tmpdir) with exist_ok=False, raising FileExistsError when two runs share a directory and timestamp.

### What is happening

If two runner invocations resolve their temporary-directory prefixes to the same writable parent directory and generate the same formatted timestamp at line 479, their generated basenames coincide, so both attempt to create the same child directory. If one invocation creates that directory and it remains present when the other executes `os.makedirs(tmpdir)` at line 481, the latter raises `FileExistsError` before reaching functional test execution.

### Why it matters

Low severity: separate functional-runner invocations, such as locally parallelized test subsets or CI jobs sharing a temporary filesystem, can fail during startup when they generate the same working-directory name, causing avoidable reruns. No consensus, script-validation, or node-runtime behavior is implicated, and the inspected source does not establish how frequently existing CI workflows encounter this condition.

## FND-308784 — ENOSPC early exit bypasses outstanding functional-test process cleanup

- Severity: **low** · Reviews: 3
- Full record: [FND-308784](https://shrincs.review/findings/FND-308784/)

When a failed functional test emits the ENOSPC diagnostic in stdout with --failfast disabled, run_tests() in test/functional/test_runner.py:704-707 calls sys.exit() before reaching its dangling-process cleanup at lines 725-729, leaving active sibling waits to delay shutdown.

### What is happening

When `failfast` is False and a failed test prints `[Errno 28] No space left on device` to `stdout`, lines 704-707 call `sys.exit(...)` directly inside the result loop and bypass the outstanding-job cleanup at lines 725-729. If parallel sibling tests remain active in `self.jobs`, their executor workers stay blocked in `Popen.wait()` at line 798. Under standard Python `ThreadPoolExecutor` shutdown semantics, interpreter exit waits for those workers to finish, potentially delaying the intended early exit while sibling tests keep running.

### Why it matters

Low severity confined to functional-test orchestration; consensus validation, cryptographic security, and node runtime are unaffected. During an indicated disk-space failure, bypassing cleanup can delay runner termination and allow sibling tests to continue running until they exit or are stopped externally.
