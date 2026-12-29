# Recorded evidence — Report the failing row when pq_script_assets decoding fails

Question: Should pq_script_assets_tests attach the row number and comment to the whole row body so decoding failures name the failing row?

## FND-291087 — pq_script_assets decoding failures do not name the row that failed

- Severity: **informational** · Reviews: 3
- Full record: [FND-291087](https://shrincs.review/findings/FND-291087/)

The test reads each row's comment first but uses it only in later check messages. A failure while decoding the transaction, a prevout, or the index escapes with no row number or comment, in a 168-row, 7,490-line file whose comments are all distinct.

### What is happening

This is about a test file, not about SHRINCS itself. The comment is
not attached to anything until the checks at line 99. The loop keeps
no row number and sets no context, so if decoding the transaction, a
prevout or the index fails, the error that escapes names neither the
row nor its comment.

### Why it matters

Only for finding the bad row. The test still fails, so nothing is
wrongly accepted. But the file has 168 rows over 7,490 lines, and
every comment is distinct, so the one field that would identify the
row is already read and then left unused on exactly the path that
needs it.
