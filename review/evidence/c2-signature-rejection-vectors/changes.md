# Changes and sources — Add leaf-0xc2 signature rejection vectors for BIP340, stateless SHRINCS and depth-0 SHRINCS

Today a 0xc2 implementation that skips BIP340 verification, or does not reject a trailing 0x00 on stateless SHRINCS, would still pass all vectors. There is also no depth-0 P2MR SHRINCS spend, valid or invalid. Add these rows to both corpora.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds wrong-message BIP340 signature cases (64 and 65 bytes, CHECKSIG, CHECKSIGVERIFY, CHECKSIGADD) and a stateless SHRINCS signature with an explicit 0x00 hash type, and funds enough outputs for them. | [FND-193121](https://shrincs.review/findings/FND-193121/) · [FND-192331](https://shrincs.review/findings/FND-192331/) |
| `test/functional/feature_p2mr.py` | Adds a depth-0 0xc2 SHRINCS leaf with a 1-byte control block, spent once with a valid signature and once with an altered one. | [FND-198823](https://shrincs.review/findings/FND-198823/) |