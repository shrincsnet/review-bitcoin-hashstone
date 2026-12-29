# Reproduction — Fix exit codes, NaN handling and subdirectory checkouts in hashstone-vectors scripts

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `contrib/hashstone-vectors/test_native_subdir.py`

## Cited source locations

- `contrib/hashstone-vectors/compare.py:33-39` (`download() reading response.read() which can raise http.client.IncompleteRead / HTTPException`) — FND-327632
- `contrib/hashstone-vectors/compare.py:49-65` (`index() calling json.loads without parse_constant rejection of NaN/Infinity`) — FND-327632
- `contrib/hashstone-vectors/compare.py:68-85` (`compare() testing field equality via json.dumps(a[k]) != json.dumps(b[k]) where NaN == NaN as text`) — FND-327632
- `contrib/hashstone-vectors/compare.py:88-113` (`main() catching only (ValueError, OSError) for exit status 2 while uncaught exceptions exit 1`) — FND-327632
- `contrib/hashstone-vectors/README.md:24-28` (`Documented CLI contract: exit 0 on match, 1 on differences, 2 on input or download error`) — FND-327632
- `contrib/hashstone-vectors/native.py:51-60` (`snapshot(work, checkout) running git -C <checkout> archive --output={work}/core.tar without --show-t`) — FND-327634
- `contrib/hashstone-vectors/native.py:217-232` (`main() accepting --checkout Path and opening core/src/test/data/pq_script_assets.json`) — FND-327634
- `contrib/hashstone-vectors/test_native.py:35-44` (`SnapshotTests exercising public snapshot(work, repo) helper only on repository root`) — FND-327634
- `contrib/hashstone-vectors/README.md:6-10` (`Documentation instructing users to run commands from contrib/hashstone-vectors`) — FND-327634

## Suggested fix for FND-327632

Catch `(ValueError, OSError, http.client.HTTPException, RecursionError)` in `main()` so all download and JSON parse failures return exit status `2`, pass `parse_constant= invalid_constant_handler` (raising `ValueError`) to `json.loads` in `index()`, and pass `allow_nan=False` to `json.dumps`.

## Suggested fix for FND-327634

In `snapshot(work, checkout)` (`native.py` lines 53–56), resolve `toplevel = subprocess.check_output(["git", "-C", str(checkout), "rev-parse", "--show-toplevel"], text=True).strip()` and `archive = work.resolve() / "core.tar"`, then run `git -C <toplevel> archive --format=tar --output=<archive> <revision>`.
