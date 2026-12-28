# Reproduction — Cover watch-only P2MR scripts in the legacy wallet migration functional test

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/wallet_migration.py`

## Cited source locations

- `src/key_io.cpp:133-200` (`DecodeDestination WitnessUnknown`) — FND-200142
- `src/wallet/scriptpubkeyman.cpp:88-102` (`LegacyDataSPKM::IsMine`) — FND-200142
- `src/wallet/scriptpubkeyman.cpp:684-755` (`LegacyDataSPKM::MigrateToDescriptor`) — FND-200142

## Suggested fix for FND-200142

Add a case that sends coins to a 34-byte `OP_2` plus 32-byte push script, imports its hex with `importaddress` into the v28.2 legacy wallet, migrates, and checks the watch-only wallet has the addr() descriptor and the balance. Also assert that `importaddress` rejects a bech32m version 2 address.
