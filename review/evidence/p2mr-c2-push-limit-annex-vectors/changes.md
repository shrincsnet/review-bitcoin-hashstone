# Changes and sources — Add P2MR leaf 0xc2 push-limit and annex vectors

All P2MR 0xc2 rows push at most 67 bytes from the script and carry no annex. The raised push limit and annex handling are therefore tested only on Taproot outputs. Add P2MR rows that mirror the existing Taproot cases, in both vector files.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds P2MR 0xc2 leaves that push 6,000 bytes (PUSHDATA2 and PUSHDATA4, accepted) and 6,001 bytes (rejected). Adds annex spends of 0, 1, 521 and 6,001 bytes on a 0xc2 leaf, plus a one-item witness starting with 0x50. All of these are also written to the asset dump. | [FND-187298](https://shrincs.review/findings/FND-187298/) · [FND-187440](https://shrincs.review/findings/FND-187440/) · [FND-279515](https://shrincs.review/findings/FND-279515/) |