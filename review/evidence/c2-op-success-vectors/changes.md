# Changes and sources — Add OP_SUCCESSx vectors for P2MR, annex combinations and the full opcode range

OP_SUCCESSx is only tested at 187 and 210 on Taproot. It is not tested on P2MR, with an annex, or against the 6,000-byte element limit. This PR adds those cases.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds leaf 0xc2 OP_SUCCESSx spends for 80 and one value from each other range below 187, an annex option for attempt(), and Taproot OP_SUCCESSx spends with a 0x50 annex, an oversized element and a relay rejection. | [FND-189161](https://shrincs.review/findings/FND-189161/) · [FND-192346](https://shrincs.review/findings/FND-192346/) |
| `test/functional/feature_p2mr.py` | Adds P2MR OP_SUCCESSx cases (0xc2 and 0xc0 with a 6001-byte element, with an annex, relay rejection of OP_SUCCESS210, and a two-element [script, annex] witness). | [FND-189161](https://shrincs.review/findings/FND-189161/) · [FND-189846](https://shrincs.review/findings/FND-189846/) |