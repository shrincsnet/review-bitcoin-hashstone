# Changes and sources — Fix exit codes, NaN handling and subdirectory checkouts in hashstone-vectors scripts

compare.py returns the diff status 1 on HTTPException/RecursionError and accepts NaN/Infinity JSON. native.py snapshot() breaks when --checkout is a subdirectory or work is relative. Make errors exit 2, reject non-finite constants, and resolve the git toplevel and an absolute work path.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/hashstone-vectors/test_native_subdir.py` | Adds a regression test showing snapshot() must archive the whole repository for a subdirectory checkout and write core.tar to a relative work directory. | [FND-327634](https://shrincs.review/findings/FND-327634/) |