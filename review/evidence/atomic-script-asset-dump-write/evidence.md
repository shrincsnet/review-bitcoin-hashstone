# Recorded evidence — Write script asset dumps atomically so an interrupted run does not erase earlier vectors

Question: Should AssetDump.write serialize the combined array first and replace the destination atomically?

## FND-289181 — AssetDump.write truncates earlier vectors before serializing, so an interrupted dump loses them

- Severity: **low** · Reviews: 0
- Full record: [FND-289181](https://shrincs.review/findings/FND-289181/)

At the pinned commit, AssetDump.write opens the destination with mode w before json.dump serializes the combined array, so an interrupted or failed dump leaves zero bytes or partial invalid JSON and earlier vectors do not survive. This concerns the Hashstone test helper, not SHRINCS consensus.

### What is happening

This concerns the test helper in the Hashstone Bitcoin branch, not SHRINCS itself. Opening the path in write mode at line 64 truncates the existing file before line 65 serializes the combined list. If the process stops or a write error occurs during serialization, the earlier vectors do not survive: the file is left empty or holds partial, unparseable JSON. Truncation happens at open, so no earlier array remains intact.

### Why it matters

Anyone accumulating shared script asset vectors by running the dumping functional tests with the dump option can lose every vector written by earlier runs. The invalid or empty file also makes each later run fail while reading it at line 61, until the file is removed by hand.
