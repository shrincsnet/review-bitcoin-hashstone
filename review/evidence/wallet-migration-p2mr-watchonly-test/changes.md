# Changes and sources — Cover watch-only P2MR scripts in the legacy wallet migration functional test

Add a case that sends coins to a P2MR script, imports it as raw hex with importaddress into a v28.2 legacy wallet, migrates, and checks the watch-only wallet's addr() descriptor and balance. Also assert that importaddress rejects a bech32m v2 address.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/wallet_migration.py` | Adds a case where a legacy wallet watches a raw-hex P2MR script, is funded, and is migrated. It checks the watch-only wallet has the addr() descriptor and the balance, and that the original wallet is left with no balance. | [FND-200142](https://shrincs.review/findings/FND-200142/) |