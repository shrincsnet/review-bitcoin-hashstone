# Changes and sources — Add budget-boundary vectors for leaf 0xc2 charges

The code charges correctly, but the 168 entries still pass if a 32-byte key costs 49 or 51, OP_CHECKSIGADD is free, or an empty signature on a 48-byte key costs 160. Add pairs of spends ending at budget exactly 0 and at -1, and optionally a fuzz check.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | The existing budget-drain helper takes an optional final step, and three new leaves use it. Each new leaf is spent with a budget of exactly its total charge (must succeed) and one less (must fail with the weight error). They cover a 32-byte key, OP_CHECKSIGADD, and an empty signature on a 48-byte key. The funded UTXO count goes up to match. | [FND-190045](https://shrincs.review/findings/FND-190045/) |