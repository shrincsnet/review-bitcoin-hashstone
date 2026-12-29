# Reproduction — Write the descriptor cache diff to the DB before updating in-memory state

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/wallet/scriptpubkeyman.cpp`

## Cited source locations

- `src/wallet/scriptpubkeyman.cpp:1586-1630` (`DescriptorScriptPubKeyMan::GetDescriptorString, UpgradeDescriptorCache`) — FND-323440
- `src/wallet/scriptpubkeyman.cpp:1055-1072` (`DescriptorScriptPubKeyMan::GetKeys`) — FND-323440
- `src/script/descriptor.cpp:427-465` (`BIP32PubkeyProvider::GetPubKey`) — FND-323440
- `src/script/descriptor.cpp:494-549` (`BIP32PubkeyProvider::ToNormalizedString`) — FND-323440
- `src/script/descriptor.cpp:3006-3102` (`DescriptorCache::MergeAndDiff`) — FND-323440
- `src/script/descriptor.h:28-91` (`DescriptorCache`) — FND-323440

## Suggested fix for FND-323440

Run `MergeAndDiff` on a local copy of `m_wallet_descriptor.cache`, persist `diff` first, and assign the updated copy only after `WriteDescriptorCacheItems` returns `true`.
