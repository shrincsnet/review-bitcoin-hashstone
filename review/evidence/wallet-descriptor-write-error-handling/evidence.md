# Recorded evidence — Handle WriteDescriptor failures and persist next_index in descriptor wallet paths

Question: Should DescriptorScriptPubKeyMan check WriteDescriptor results, avoid writing a stale reserved index on error, and persist next_index in MarkUnusedAddresses before a failing TopUp?

## FND-323199 — DescriptorScriptPubKeyMan discards WriteDescriptor failure returns and writes stale reserved index on error

- Severity: **low** · Reviews: 2
- Full record: [FND-323199](https://shrincs.review/findings/FND-323199/)

In bitcoin-hashstone/bitcoin 50004e9dcfe7 (src/wallet/scriptpubkeyman.cpp:960-962, 1037-1053, 1171-1172), GetNewDestination, ReturnDestination, and TopUpWithDB discard bool WriteDescriptor returns after RAM mutation, and GetReservedDestination writes index on error.

### What is happening

First, three sites mutate `m_wallet_descriptor` in RAM and ignore `WriteDescriptor`'s `bool` return: `GetNewDestination` (`L960-962`) calls `IncIndex()`, ignores `WriteDescriptor`, and returns `dest`, so a DB write failure hands out an address that is reissued after reload; `ReturnDestination` (`L1049-1052`) calls `DecIndex()` and ignores `WriteDescriptor`; and `TopUpWithDB` (`L1171-1172`) calls `SetRangeEnd(new_range_end)` and ignores `batch.WriteDescriptor`.

Second, `GetReservedDestination` (`L1037-1043`) executes `index = m_wallet_descriptor.GetNext() - 1;` without checking whether `GetNewDestination(type)` succeeded, overwriting `index` with the previously issued live destination index on error.

### Why it matters

Under healthy storage `WriteDescriptor` succeeds, and `ReserveDestination::GetReservedDestination` checks `if (!op_address)` before using `index`. Under transient DB write failures (disk full, read-only mount, SQLite error), discarding `WriteDescriptor` failure allows `GetNewDestination` to hand out an unpersisted address that rolls back and repeats after restart. This is a low-severity durability defect.

## FND-323479 — MarkUnusedAddresses skips persisting next_index when locked TopUp fails during range extension

- Severity: **low** · Reviews: 1
- Full record: [FND-323479](https://shrincs.review/findings/FND-323479/)

In bitcoin-hashstone/bitcoin 50004e9dcfe7 (src/wallet/scriptpubkeyman.cpp:1104-1207), MarkUnusedAddresses advances next_index via IncIndex() without calling WriteDescriptor. When locked TopUpWithDB needs range extension on hardened-ranged descriptors, L1148 fails before L1172.

### What is happening

In `TopUpWithDB` (`L1127-1131`), when a ranged descriptor advances `next_index` so `target_end = GetNext() + m_keypool_size` satisfies `GetEnd() < target_end <= INT32_MAX`, `new_range_end` exceeds `m_max_cached_index + 1` and the `L1142` loop expands index `m_max_cached_index + 1`. For a hardened-ranged descriptor (`DeriveType::HARDENED_RANGED`, `src/script/descriptor.cpp:419-437,451-462`), parent xpubs are not cached; while the encrypted wallet is locked (`GetKeys()` at `L1058-1071` returns empty), `ExpandFromCache` (`L1147`) and `Expand` (`L1148`) both fail, returning `false` before `L1172` `batch.WriteDescriptor`. `MarkUnusedAddresses` logs the failure and returns with `next_index` unpersisted. (When `target_end <= GetEnd()` or `target_end > INT32_MAX`, the loop skips expansion and reaches `L1172`.)

### Why it matters

`MarkUnusedAddresses` expects `TopUp()` to fail when locked (`L1202`), yet couples `IncIndex()` persistence to `TopUp()` succeeding. Because `Load()` (`L1511-1542`) does not update `next_index`, reloading without external caller replay or persistence rolls `next_index` back and can let `GetNewDestination` reissue an already-observed lookahead script.
