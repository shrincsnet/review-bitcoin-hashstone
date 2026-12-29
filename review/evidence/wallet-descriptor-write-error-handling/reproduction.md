# Reproduction — Handle WriteDescriptor failures and persist next_index in descriptor wallet paths

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/wallet/scriptpubkeyman.h`

## Cited source locations

- `src/wallet/scriptpubkeyman.cpp:927-964` (`DescriptorScriptPubKeyMan::GetNewDestination`) — FND-323199
- `src/wallet/scriptpubkeyman.cpp:1037-1053` (`DescriptorScriptPubKeyMan::GetReservedDestination, ReturnDestination`) — FND-323199
- `src/wallet/scriptpubkeyman.cpp:1170-1178` (`DescriptorScriptPubKeyMan::TopUpWithDB`) — FND-323199
- `src/wallet/scriptpubkeyman.h:340-358` (`DescriptorScriptPubKeyMan`) — FND-323199
- `src/wallet/scriptpubkeyman.cpp:850-964` (`DescriptorScriptPubKeyMan::LoadFromStorage, IncIndex, GetNewDestination`) — FND-323479
- `src/wallet/scriptpubkeyman.cpp:1055-1207` (`DescriptorScriptPubKeyMan::GetKeys, TopUp, TopUpWithDB, MarkUnusedAddresses`) — FND-323479
- `src/wallet/scriptpubkeyman.cpp:1511-1557` (`DescriptorScriptPubKeyMan::Load, WriteDescriptor`) — FND-323479
- `src/script/descriptor.cpp:414-465` (`BIP32PubkeyProvider::GetPubKey`) — FND-323479
- `src/script/descriptor.cpp:3006-3102` (`DescriptorCache::MergeAndDiff`) — FND-323479
- `src/script/descriptor.h:28-91` (`DescriptorCache`) — FND-323479

## Suggested fix for FND-323199

Persist a candidate copy of `m_wallet_descriptor` before mutating in-memory state (or roll back on `false`), return an error if `WriteDescriptor` fails, mark `WriteDescriptor` `[[nodiscard]]`, and guard `index` assignment in `GetReservedDestination` with `if (op_dest)`.

## Suggested fix for FND-323479

Call `WriteDescriptor()` (with error handling) in `MarkUnusedAddresses` after the `IncIndex()` loop modifies `next_index` and before invoking `TopUp()`.
