# Reproduction — Fix temp dir collisions, CSV newlines, and ENOSPC cleanup in functional test runner

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/test_runner.py`

## Cited source locations

- `test/functional/test_runner.py:710-766` (`run_tests() call site and write_results() CSV output helper`) — FND-308255
- `test/functional/test_runner.py:442-484` (`main() tmpdir formatting and os.makedirs call`) — FND-308286
- `test/functional/test_runner.py:638-852` (`run_tests() ENOSPC exit and TestHandler.get_next()`) — FND-308784

## Suggested fix for FND-308255

Pass `newline=""` to `open(filepath, mode="w", newline="")` at line 758 so `csv.writer` controls record terminators directly without extra platform-dependent newline translation.

## Suggested fix for FND-308286

Create the parent prefix with `os.makedirs(args.tmpdirprefix, exist_ok=True)` and allocate an isolated directory via `tempfile.mkdtemp(prefix=..., dir=args.tmpdirprefix)` rather than setting `exist_ok=True` on a shared path, preserving readable timestamps with exclusive creation. Add a deterministic unit test fixing the timestamp across two allocations.

## Suggested fix for FND-308784

Route the ENOSPC exit at `test/functional/test_runner.py:704-707` through coordinated outstanding-job cleanup that tracks accessible child handles, terminates and reaps remaining children where policy requires, shuts down the executor after unblocking waits, and keeps temporary directories alive until active jobs finish.
