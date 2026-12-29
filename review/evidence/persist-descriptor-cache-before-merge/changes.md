# Changes and sources — Write the descriptor cache diff to the DB before updating in-memory state

MergeAndDiff mutates the in-memory cache before WriteDescriptorCacheItems. After a write failure, a retry sees a non-empty cache and returns without persisting. Merge into a local copy and assign it only after the write succeeds.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/scriptpubkeyman.cpp` | Merge the new cache entries into a local copy and only assign it to the live cache after the DB write succeeds, so a failed write can be retried in the same process. | [FND-323440](https://shrincs.review/findings/FND-323440/) |