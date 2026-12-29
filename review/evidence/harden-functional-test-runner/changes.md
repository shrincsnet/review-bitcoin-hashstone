# Changes and sources — Fix temp dir collisions, CSV newlines, and ENOSPC cleanup in functional test runner

Three small, independent robustness fixes in the same file. Open the CSV output with newline="" so csv.writer controls line terminators and no extra CR is emitted on Windows. Allocate the per-run temp directory with tempfile.mkdtemp so concurrent runs in the same second do not raise FileExistsError. Route the ENOSPC exit through the same dangling-process cleanup used by the normal exit path.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_runner.py` | Allocate the per-run temp directory with mkdtemp (keeping the timestamp in the prefix) after ensuring the parent exists, so same-second runs do not collide. | [FND-308286](https://shrincs.review/findings/FND-308286/) |
| `test/functional/test_runner.py` | Open the results CSV with newline="" so csv.writer's CRLF terminators are not translated into CR CR LF on Windows. | [FND-308255](https://shrincs.review/findings/FND-308255/) |
| `test/functional/test_runner.py` | On the out-of-space early exit, kill remaining child tests (same mechanism as the existing dangling-process cleanup) instead of exiting while siblings keep running. | [FND-308784](https://shrincs.review/findings/FND-308784/) |