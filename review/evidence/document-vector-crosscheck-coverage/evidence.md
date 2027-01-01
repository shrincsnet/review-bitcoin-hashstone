# Recorded evidence — Document and refresh cross-check coverage against the current pq_script_assets.json

Question: Should the recorded cross-check results be re-run against the current 168-row pq_script_assets.json, or at least state which row groups the 153 recorded cases do not cover?

## FND-355246 — The 153 cross-checked cases miss leaf versions and rows in pq_script_assets.json

- Severity: **informational** · Reviews: 3
- Full record: [FND-355246](https://shrincs.review/findings/FND-355246/)

No: the 153 shared cases are an older 153-row fixture; the pinned pq_script_assets.json has 168 rows, including 0xc4 future leaves, 0xc0 leaves and P2MR 0xc2-leaf drop rows that no cross-checked case covers.

### What is happening

This is not about SHRINCS itself, but about test coverage between two implementations. The 153 cases split into 75 checkshrincs, 44 p521 and 34 p2mr cases, so they are not the same set as the 168 rows. Whole groups in the current file, such as the 0xc4 future leaves, the 0xc0 leaves inside the c2 corpus and the P2MR rows spending a 0xc2 leaf with a large element, have no counterpart among the 153.

### Why it matters

Yes, modestly. A disagreement between the two verifiers on an uncovered leaf version or row group would not show up in the recorded cross-check, so the 153 agreeing cases give less assurance than their number suggests. No wrong verdict is shown; this is a coverage gap only.
