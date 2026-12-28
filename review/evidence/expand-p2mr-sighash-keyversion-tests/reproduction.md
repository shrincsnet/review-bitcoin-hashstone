# Reproduction — Add P2MR functional tests for sighash flags, multi-input spends, undefined hash types and mismatched key_version

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:148-158` — FND-187608
- `test/functional/feature_p2mr.py:294-345` — FND-187608
- `src/script/interpreter.cpp:1666-1668` — FND-187608
- `test/functional/test_framework/script.py:849-853` — FND-187608
- `test/functional/feature_tapscript_c2.py:202-214` — FND-187608
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-187608
- `test/functional/feature_p2mr.py:155-158` — FND-187662
- `test/functional/feature_p2mr.py:294-369` — FND-187662
- `test/functional/test_framework/script.py:818` — FND-187662
- `test/functional/test_framework/script.py:854-857` — FND-187662
- `test/functional/feature_tapscript_c2.py:358` — FND-187662
- `test/functional/feature_p521_tapscript.py:253-256` — FND-187662
- `bip-tapscript-c2.md:154-158` — FND-187662
- `bip-tapscript-c2.md:228-238` — FND-187662
- `bip-tapscript-c2.md:419-423` — FND-187662
- `bip-tapscript-c2/test-vectors.json:17` — FND-187662
- `bip-tapscript-c2/test-vectors.json:88-98` — FND-187662
- `bip-tapscript-c2/test-vectors.json:110-111` — FND-187662
- `bip-tapscript-c2/test-vectors.json:197-201` — FND-187662
- `src/test/data/pq_script_assets.json:317` — FND-187662
- `src/test/data/pq_script_assets.json:6770` — FND-187662
- `src/test/data/pq_script_assets.json:6791` — FND-187662
- `src/script/interpreter.cpp:1603-1616` — FND-187662
- `src/script/interpreter.cpp:1681` — FND-187662
- `src/script/interpreter.cpp:1898` — FND-187662
- `src/script/interpreter.cpp:1923` — FND-187662
- `src/script/interpreter.h:209-219` — FND-187662
- `src/script/interpreter.h:344` — FND-187662
- `test/functional/feature_p2mr.py:148-158` (`P2MRTest.spend and P2MRTest.sighash`) — FND-187846
- `test/functional/feature_tapscript_c2.py:326-345` (`taproot_construct P2TR-only sighash tests`) — FND-187846
- `src/test/data/pq_script_assets.json:1-20` (`generated P2MR script-asset vectors`) — FND-187846
- `test/functional/test_framework/script.py:818-859` — FND-187634
- `test/functional/feature_p2mr.py:154-158` — FND-187634
- `test/functional/feature_p2mr.py:294-369` — FND-187634
- `src/script/interpreter.cpp:1631-1635` — FND-187634
- `test/functional/feature_tapscript_c2.py:329-347` — FND-187634
- `src/test/data/pq_script_assets.json:2794-6544` — FND-187634
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1584-1595` — FND-187634

## Suggested fix for FND-187608

Add a two-input, one-output P2MR spend that signs input 1 with SIGHASH_SINGLE and expects the invalid signature hash type error, and add a matching P2MR row to test-vectors.json.

## Suggested fix for FND-187662

Add negative P2MR 0xc2 cases to feature_p2mr.py that sign a SHRINCS spend with key_version 0x04 and 0x00, and a P-521 spend with key_version 0x03, and expect the signature-check error the Taproot tests expect.

## Suggested fix for FND-187846

Add `hash_type` and `input_index` parameters to `P2MRTest.sighash`, add a multi-input spend helper in `feature_p2mr.py`, and cover explicit `SIGHASH_ALL`, `SIGHASH_NONE`, `SIGHASH_SINGLE`, `SIGHASH_ANYONECANPAY`, and `input_index = 1` P2MR spends, regenerating `src/test/data/pq_script_assets.json`.

## Suggested fix for FND-187634

Add P2MR 0xc0 and 0xc2 attempts that append 0x00, 0x04, 0x80 and 0x84 to the signature and expect the respective hash-type error, as feature_tapscript_c2.py lines 346-347 do for Taproot 0xc2. Give the file sighash helper a hash_type argument and add matching P2MR rows to pq_script_assets.json.
