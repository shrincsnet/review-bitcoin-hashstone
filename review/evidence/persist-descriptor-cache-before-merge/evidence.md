# Recorded evidence — Write the descriptor cache diff to the DB before updating in-memory state

Question: Should UpgradeDescriptorCache persist its diff before assigning the merged cache, so a failed DB write can be retried?

## FND-323440 — UpgradeDescriptorCache mutates cache before DB write, letting an in-process retry skip persistence

- Severity: **low** · Reviews: 2
- Full record: [FND-323440](https://shrincs.review/findings/FND-323440/)

In bitcoin-hashstone/bitcoin 50004e9dcfe7 (src/wallet/scriptpubkeyman.cpp:1603-1630), UpgradeDescriptorCache calls MergeAndDiff before WriteDescriptorCacheItems. After a DB write failure, an in-process retry hits L1611 (size() > 0) and returns without persisting.

### What is happening

At `src/wallet/scriptpubkeyman.cpp:1626-1629`, `MergeAndDiff` mutates `m_wallet_descriptor.cache` in place (`src/script/descriptor.cpp:3048-3087`) before `WriteDescriptorCacheItems` executes. If the write returns `false`, L1628 throws without rolling back the cache. If the same live instance retries without a prior restart, L1611 sees cached entries and returns without writing to disk.

### Why it matters

A transient DB write failure creates in-memory/database divergence. If an external caller retries on the same live instance and sets the wallet flag after the clean return, reloads can leave disk entries missing while L1606 skips future upgrades, causing conditional locked-wallet normalized export failures; unlocked export retains the fallback.
