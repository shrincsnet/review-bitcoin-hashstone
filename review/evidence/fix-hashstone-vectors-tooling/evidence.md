# Recorded evidence — Fix exit codes, NaN handling and subdirectory checkouts in hashstone-vectors scripts

Question: Should compare.py and native.py fail cleanly on HTTP/recursion errors, NaN fixtures, and subdirectory --checkout paths?

## FND-327632 — compare.py exits with status 1 on HTTP protocol and recursion errors and passes NaN fixtures

- Severity: **low** · Reviews: 3
- Full record: [FND-327632](https://shrincs.review/findings/FND-327632/)

In bitcoin-hashstone/bitcoin 229c3c2b3ffd, contrib/hashstone-vectors/compare.py exits with diff status 1 instead of error status 2 on HTTPException/RecursionError and passes NaN/Infinity JSON with status 0.

### What is happening

`main()` (`compare.py` lines 97–109) catches only `(ValueError, OSError)`. In Python's standard library, `http.client.HTTPException` (including `IncompleteRead` from `response.read()` at line 36 and `BadStatusLine`) and `RecursionError` (from `json.loads` at line 50 on deeply nested malformed input) inherit from `Exception` / `RuntimeError` rather than `ValueError` or `OSError`, causing Python to exit with status `1` (misreporting an I/O or parse failure as fixture differences). Additionally, `index()` omits `parse_constant` rejection and `compare()` compares `json.dumps` strings (`"NaN" == "NaN"`), returning exit `0` on RFC-8259-invalid `NaN`/`Infinity` files.

### Why it matters

Consensus validation in `bitcoind` does not execute `compare.py`. However, CI or automation scripts branching on `compare.py` exit status `1` versus `2` misclassify truncated HTTP downloads and malformed nested files as consensus fixture diffs, while `--strict --files` passes `NaN`/`Infinity` JSON rejected by Core `UniValue` and `serde_json`.

## FND-327634 — native.py snapshot exports a partial subtree on subdirectory --checkout and misresolves relative work

- Severity: **low** · Reviews: 3
- Full record: [FND-327634](https://shrincs.review/findings/FND-327634/)

In bitcoin-hashstone/bitcoin 229c3c2b3ffd, contrib/hashstone-vectors/native.py snapshot() runs git -C <checkout> archive without --show-toplevel or work.resolve(), crashing on subdirectory --checkout.

### What is happening

`snapshot(work, checkout)` (`native.py` lines 51–60) runs `git -C <checkout> archive --format=tar --output={work}/core.tar HEAD` without resolving `<checkout>` via `git rev-parse --show-toplevel` or resolving `work.resolve()`. When `--checkout` is any subdirectory of a git working tree (such as `--checkout .` from `contrib/hashstone-vectors`), `git archive` exits `0` while archiving only that subdirectory's subtree, crashing at line 231 with `FileNotFoundError` on `core/src/test/data/pq_script_assets.json`. For direct library callers of `snapshot(work, checkout)`, a relative `work` path also resolves `--output` inside `<checkout>`.

### Why it matters

Consensus validation in `bitcoind` is unaffected, and `main()` passes an absolute `Path.cwd()` temporary directory when `--checkout` points to the repository root. However, CLI invocations passing a git subdirectory to `--checkout` crash with an opaque `FileNotFoundError`, and direct `snapshot(work, checkout)` callers with relative `work` write into `<checkout>` or fail at `tarfile.open`.
