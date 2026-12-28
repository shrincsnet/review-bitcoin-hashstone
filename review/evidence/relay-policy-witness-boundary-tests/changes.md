# Changes and sources — Add relay-policy boundary tests for witness item caps on P2MR and Taproot

IsWitnessStandard applies several size and shape limits, but the tests pin them on only one output type or only in blocks. This PR adds the missing relay and testmempoolaccept boundary checks so any edit to these limits fails a test.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds P2MR relay checks for the 5,778/5,779-byte 0xc2 item cap and the 80-byte 0xc0 item, a pre-activation check that an oversized 0xc2 item gives bad-witness-nonstandard, a one-element P2MR witness reaching script validation, and a lone 0x50-led Taproot element not being treated as an annex. | [FND-186596](https://shrincs.review/findings/FND-186596/) · [FND-190648](https://shrincs.review/findings/FND-190648/) · [FND-192588](https://shrincs.review/findings/FND-192588/) · [FND-204980](https://shrincs.review/findings/FND-204980/) |
| `test/functional/feature_tapscript_c2.py` | Relays the 6,010-byte push_max leaf, expecting acceptance, so the leaf script cannot silently become subject to the 5,778-byte item cap. Funds one more output for it. | [FND-187248](https://shrincs.review/findings/FND-187248/) |