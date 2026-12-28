# Changes and sources — Extend pubkey-length dispatch vectors and add a 0xc0 weight-versus-discourage relay test

The vector files test keys at the 32/48/66 thresholds but not their lower neighbors, and the unknown-key (48/66 byte) cases are not covered for P2MR. Relay tests also do not pin the order of the weight debit and the discourage check at the boundary.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds 31-, 47- and 65-byte unknown-key leaves in 0xc2, and 0xc0 leaves with a 48- or 66-byte key behind 26 BIP340 checks. Relay tests spend those leaves with exactly 50 and 49 weight left and expect the discourage error and the weight error respectively. The funded UTXO count is raised to cover the extra spends. | [FND-190764](https://shrincs.review/findings/FND-190764/) · [FND-193687](https://shrincs.review/findings/FND-193687/) |