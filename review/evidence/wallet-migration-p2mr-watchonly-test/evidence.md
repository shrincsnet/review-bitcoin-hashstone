# Recorded evidence — Cover watch-only P2MR scripts in the legacy wallet migration functional test

Question: Should wallet_migration.py import a P2MR script into a legacy wallet and verify it migrates to an addr() descriptor with its balance?

## FND-200142 — wallet_migration.py does not test a watched P2MR script imported as raw hex

- Severity: **informational** · Reviews: 3
- Full record: [FND-200142](https://shrincs.review/findings/FND-200142/)

At b469e9c9, test/functional/wallet_migration.py imports P2PKH, P2SH, P2WSH, multisig and P2TR scripts into a v28.2 legacy wallet but never a P2MR script: no 34-byte OP_2 hex script and no bech32m v2 address. Legacy importaddress in 28.2/29.5 accepts such hex, so the migration path is untested.

### What is happening

This finding is about Bitcoin Core's legacy wallet migration test, not about SHRINCS itself. test/functional/wallet_migration.py at this commit creates legacy wallets on a v28.2 node (lines 57-65, 84-90) and imports P2PKH, P2SH, P2WSH, multisig and P2TR scripts (lines 1009-1018, 1570-1572), but never imports a P2MR script: no 34-byte `OP_2` plus 32-byte push hex and no bech32m version 2 address reaches `importaddress` or `importmulti`.

### Why it matters

The migration code handles a watched P2MR script as an addr() descriptor in the watch-only wallet. Because the functional test never feeds such a script into migration, a regression that skipped it, failed descriptor inference or dropped its balance would still pass. No current behaviour defect is claimed; this is a test-coverage gap.
