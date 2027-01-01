# Cross-check coverage notes

The recorded cross-check results (see `results/p521-2026-12-21.json`) report
153 shared cases. Those cases come from an older version of the fixture and
were pinned by the digest in `compare.py`. They split into 75 checkshrincs
cases, 44 p521 cases and 34 p2mr cases.

The current `src/test/data/pq_script_assets.json` has 168 rows, so the recorded
results are not a cross-check of the whole current file.

## Row groups in the current fixture NOT covered by the 153 recorded cases

- Leaves with version `0xc4` (future leaf versions), both in the c2 corpus and
  in the P2MR corpus.
- Leaves with version `0xc0` that sit inside the c2 corpus.
- P2MR rows that spend a `0xc2` leaf with a large element (the `c2_drop`
  rows).

## Status

The cross-check has not yet been re-run against the current 168-row fixture.
Until it is, treat the results file as covering only the 153 cases above.
When it is re-run, update the shared total in the results file and this note,
and record the fixture row count the run was produced against.
