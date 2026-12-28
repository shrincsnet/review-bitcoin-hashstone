# Changes and sources — Add P2MR functional tests for sighash flags, multi-input spends, undefined hash types and mismatched key_version

The P2MR functional test only signs one-input, one-output spends with hash_type 0 and input_index 0, and always uses the correct key_version. A P2MR-path regression in SIGHASH_SINGLE bounds, hash-type validation or key_version separation would pass the suite. This PR adds those negative and positive cases and matching vector rows.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | The sighash helper now takes hash_type and input_index. A two-input spend helper and new cases cover explicit sighash flags, a second input, an unmatched SIGHASH_SINGLE, undefined hash-type bytes on 0xc0 and 0xc2 signatures, and wrong key_version on SHRINCS and P-521 signatures. | [FND-187608](https://shrincs.review/findings/FND-187608/) · [FND-187662](https://shrincs.review/findings/FND-187662/) · [FND-187846](https://shrincs.review/findings/FND-187846/) · [FND-187634](https://shrincs.review/findings/FND-187634/) |