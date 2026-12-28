# Reproduction — Add 0xc2 checksig vectors for unknown keys, empty keys, mixed-type CHECKSIGADD and reserved key bits

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:154-159` — FND-198999
- `bip-tapscript-c2.md:195-212` — FND-198999
- `src/script/interpreter.cpp:379-421` — FND-198999
- `bip-tapscript-c2/test-vectors.json:28-42` — FND-198999
- `bip-tapscript-c2/test-vectors.json:149-150` — FND-198999
- `src/test/data/pq_script_assets.json:548-614` — FND-198999
- `src/script/interpreter.cpp:1628-1634` — FND-198999
- `test/functional/feature_tapscript_c2.py:385-389` — FND-198999
- `test/functional/feature_p521_tapscript.py:269` — FND-198999
- `src/test/large_stack_item_tests.cpp:162-206` — FND-198999
- `bip-tapscript-c2/test-vectors.json:200` — FND-198999
- `src/test/data/pq_script_assets.json:2646` — FND-198999
- `src/test/data/pq_script_assets.json:6896` — FND-198999
- `bip-tapscript-c2.md:172-223` — FND-202394
- `bip-tapscript-c2.md:491-520` — FND-202394
- `bip-tapscript-c2/test-vectors.json:28-33` — FND-202394
- `bip-tapscript-c2/test-vectors.json:39-44` — FND-202394
- `src/script/interpreter.cpp:368-424` — FND-202394
- `src/script/interpreter.cpp:1171-1193` — FND-202394
- `src/script/interpreter.cpp:1906-1928` — FND-202394
- `src/script/script_error.cpp:24-25` — FND-202394
- `src/script/script_error.cpp:80-81` — FND-202394
- `src/script/script_error.cpp:120-127` — FND-202394
- `src/test/data/pq_script_assets.json:548-667` — FND-202394
- `src/test/data/pq_script_assets.json:780-918` — FND-202394
- `src/test/pq_script_assets_tests.cpp:94-112` — FND-202394
- `test/functional/feature_tapscript_c2.py:192-200` — FND-202394
- `test/functional/feature_tapscript_c2.py:240-280` — FND-202394
- `test/functional/feature_tapscript_c2.py:384-391` — FND-202394
- `test/functional/feature_tapscript_c2.py:425-427` — FND-202394
- `test/functional/test_framework/script_assets.py:16-21` — FND-202394
- `src/test/script_tests.cpp:71` — FND-202394
- `src/test/script_tests.cpp:948-950` — FND-202394
- `src/test/script_tests.cpp:1722-1730` — FND-202394
- `src/test/fuzz/script_flags.cpp:27-78` — FND-202394
- `src/test/fuzz/script.cpp:108-126` — FND-202394
- `src/test/fuzz/script_interpreter.cpp:19-47` — FND-202394
- `src/test/large_stack_item_tests.cpp:25-115` — FND-202394
- `src/test/large_stack_item_tests.cpp:162-206` — FND-202394
- `bip-tapscript-c2.md:150-202` — FND-199354
- `bip-tapscript-c2.md:247-253` — FND-199354
- `bip-tapscript-c2/test-vectors.json:192-198` — FND-199354
- `src/test/data/pq_script_assets.json:1-7490` — FND-199354
- `src/test/data/pq_script_assets.json:607-626` — FND-199354
- `src/test/data/pq_script_assets.json:933-954` — FND-199354
- `src/test/data/pq_script_assets.json:3036-3057` — FND-199354
- `src/test/data/pq_script_assets.json:3144-3165` — FND-199354
- `src/test/data/pq_script_assets.json:3274-3295` — FND-199354
- `src/test/data/pq_script_assets.json:7215-7259` — FND-199354
- `src/script/interpreter.cpp:368-424` — FND-199354
- `src/script/interpreter.cpp:1196-1214` — FND-199354
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-199354
- `test/functional/feature_tapscript_c2.py:265-279` — FND-199354
- `test/functional/feature_tapscript_c2.py:425-439` — FND-199354
- `bip-tapscript-c2/test-vectors.json:121-128` (`Entries 119-126 on lines 121-128: reserved-bit key 0x82 (119-120), x = p (121-122), x with no point `) — FND-187587
- `bip-tapscript-c2/test-vectors.json:3-202` (`The 200 entries: census of 66-byte key pushes and 132/133-byte signature first bytes`) — FND-187587
- `bip-p521-schnorr.md:54-55` (`encode_point first byte bits 6 to 1 zero (L54); decode_point fails when enc[0] & 0x7e != 0, and the `) — FND-187587
- `bip-tapscript-c2.md:491-520` (`Test vectors section: 200 spends, 82 invalid, entry fields and groups (p521/ at L515-517; error is B`) — FND-187587
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript: p521_key is a 66-byte key in a 0xc2 leaf; success = !sig.empty() (L381); Chec`) — FND-187587
- `src/script/interpreter.cpp:1884-1903` (`CheckP521Signature: size and hash-type checks, sighash at key_version 0x04 (L1898), VerifyP521Signat`) — FND-187587
- `src/script/p521.cpp:23-33` (`P521Verify: size check, then parse && verify`) — FND-187587
- `src/script/p521.h:14-15` (`P521_PUBKEY_SIZE 66 and P521_SIGNATURE_SIZE 132`) — FND-187587

## Suggested fix for FND-198999

Add to both vector files and the asset replay a spend whose leaf checks an unknown-size key with a
non-empty signature ending in 0x00, 0x04, 0x80, 0x84 or 0xff, expected satisfied. A 65-byte and a
133-byte signature with such a last byte cover implementations that read the extra byte only at
known-key lengths.

## Suggested fix for FND-202394

Add 0xc2 rows for a 49-byte key under OP_CHECKSIGVERIFY with a non-empty signature (satisfied, continues) and an empty signature (fails, Core reports the CHECKSIGVERIFY error), plus a 0-byte key with empty and non-empty signatures (fails with Empty public key in tapscript), to the shared fixture and BIP test vectors.

## Suggested fix for FND-199354

Add threshold scripts with four keys, one of each type, empty signatures at unsatisfied positions, and witnesses with a budget equal to the charges and one below, exercising the empty/unknown order, the four costs, and the n counter together.

## Suggested fix for FND-187587

Add entries whose key sets bit 2 (0x84), bit 5 (0xA0) or bit 6 (0xC0) with its point's signature, so masking those bits away changes a verdict; and note that x = 0 acceptance is only asserted by parse-level tests.
