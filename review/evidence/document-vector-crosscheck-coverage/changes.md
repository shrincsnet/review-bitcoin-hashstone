# Changes and sources — Document and refresh cross-check coverage against the current pq_script_assets.json

The recorded cross-check covers 153 shared cases from an older fixture. The pinned pq_script_assets.json has 168 rows, including 0xc4 future-version leaves, 0xc0 leaves and P2MR 0xc2-leaf drop rows that no cross-checked case exercises. The PR either refreshes the results against the current file or states plainly which row groups are uncovered, so readers do not assume full coverage.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/hashstone-vectors/COVERAGE.md` | New note stating that the 153 recorded cross-checked cases predate the current 168-row fixture and listing the uncovered row groups (0xc4 future leaves, 0xc0 leaves in the c2 corpus, P2MR 0xc2-leaf drop rows). | [FND-355246](https://shrincs.review/findings/FND-355246/) |