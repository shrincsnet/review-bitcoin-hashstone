# Changes and sources — Correct feature_tapscript_c2.py docstring to list 66-byte P-521 keys as known

The test header describes only 32- and 48-byte keys as known, but the draft spec and node treat 66 bytes as P-521. A reader following the docstring would expect the unknown-type charge of 50 rather than 201. This PR corrects the comment.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | The module docstring now lists 32-byte BIP340, 66-byte P-521 (key_version 0x04, covered by feature_p521_tapscript.py) and unknown nonzero sizes, says an empty key fails, and notes that 48- and 66-byte keys stay unknown under leaf version 0xc0. | [FND-197220](https://shrincs.review/findings/FND-197220/) |