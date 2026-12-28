# Changes and sources — Add 0xc2 checksig vectors for unknown keys, empty keys, mixed-type CHECKSIGADD and reserved key bits

Unknown-type keys are only tested with signatures ending in 0x01. CHECKSIGVERIFY is never tested with 49-byte or empty keys. No four-key CHECKSIGADD script exists. P-521 keys only exercise reserved bit 1. A lenient or incorrect implementation passes all of these today.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | Adds unknown-key signatures with trailing bytes 0x00/0x04/0x80/0x84/0xff, CHECKSIGVERIFY on 49-byte and empty keys, and a four-key mixed CHECKSIGADD threshold, and funds 16 more outputs for them. | [FND-198999](https://shrincs.review/findings/FND-198999/) · [FND-202394](https://shrincs.review/findings/FND-202394/) · [FND-199354](https://shrincs.review/findings/FND-199354/) |