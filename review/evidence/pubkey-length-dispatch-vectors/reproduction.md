# Reproduction — Extend pubkey-length dispatch vectors and add a 0xc0 weight-versus-discourage relay test

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:541-560` — FND-190764
- `src/test/data/pq_script_assets.json:627-647` — FND-190764
- `src/test/data/pq_script_assets.json:773-845` — FND-190764
- `bip-tapscript-c2.md:150-170` — FND-190764
- `bip-tapscript-c2/test-vectors.json:28-42` — FND-190764
- `bip-tapscript-c2/test-vectors.json:149-151` — FND-190764
- `bip-tapscript-c2/test-vectors.json:200` — FND-190764
- `src/test/data/pq_script_assets.json:2639-2656` — FND-187553
- `src/test/data/pq_script_assets.json:6889-6906` — FND-187553
- `src/test/data/pq_script_assets.json:2787-2806` — FND-187553
- `src/test/data/pq_script_assets.json:3209-3229` — FND-187553
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-187553
- `src/script/interpreter.cpp:378-380` — FND-187553
- `src/script/interpreter.cpp:2133-2148` — FND-187553
- `src/script/interpreter.cpp:2222-2251` — FND-187553
- `bip-0360.mediawiki:224-239` — FND-187553
- `bip-tapscript-c2.md:17-32` — FND-187553
- `bip-tapscript-c2.md:306-308` — FND-187553
- `src/script/interpreter.cpp:378-421` — FND-193687
- `src/script/interpreter.cpp:2144-2146` — FND-193687
- `src/script/script.h:67` — FND-193687
- `src/script/script.h:72` — FND-193687
- `src/script/script.h:82-83` — FND-193687
- `src/script/script.h:91` — FND-193687
- `src/script/script_error.h:62` — FND-193687
- `src/script/script_error.h:88` — FND-193687
- `src/script/script_error.cpp:80-81` — FND-193687
- `src/script/script_error.cpp:120-121` — FND-193687
- `src/policy/policy.h:58` — FND-193687
- `src/policy/policy.h:102-110` — FND-193687
- `src/policy/policy.h:118-131` — FND-193687
- `src/policy/policy.cpp:325-357` — FND-193687
- `src/validation.cpp:1128-1136` — FND-193687
- `src/validation.cpp:2329-2372` — FND-193687
- `test/functional/feature_tapscript_c2.py:114-117` — FND-193687
- `test/functional/feature_tapscript_c2.py:192-200` — FND-193687
- `test/functional/feature_tapscript_c2.py:216-230` — FND-193687
- `test/functional/feature_tapscript_c2.py:310` — FND-193687
- `test/functional/feature_tapscript_c2.py:386-387` — FND-193687
- `test/functional/feature_tapscript_c2.py:471-472` — FND-193687
- `test/functional/feature_p521_tapscript.py:69` — FND-193687
- `test/functional/feature_p521_tapscript.py:110` — FND-193687
- `test/functional/feature_p521_tapscript.py:133` — FND-193687
- `test/functional/feature_p521_tapscript.py:221-225` — FND-193687
- `test/functional/feature_p521_tapscript.py:269` — FND-193687
- `test/functional/feature_p521_tapscript.py:318-335` — FND-193687
- `test/functional/feature_taproot.py:1095-1154` — FND-193687
- `test/functional/feature_p2mr.py:184-190` — FND-193687
- `test/functional/feature_p2mr.py:305-346` — FND-193687
- `test/functional/test_framework/script_assets.py:16-17` — FND-193687
- `src/test/data/pq_script_assets.json:2645-2654` — FND-193687
- `src/test/data/pq_script_assets.json:6895-6904` — FND-193687
- `src/test/pq_script_assets_tests.cpp:25-28` — FND-193687
- `src/test/pq_script_assets_tests.cpp:75-121` — FND-193687
- `bip-tapscript-c2.md:150-172` — FND-193687
- `bip-tapscript-c2.md:190-202` — FND-193687
- `bip-tapscript-c2.md:454-467` — FND-193687

## Suggested fix for FND-190764

Add non-empty-signature unknown-key rows for 31-, 47-, and 65-byte keys to both files, and add the 67- and 133-byte SEC1 rows to pq_script_assets.json so both files pin the same boundaries.

## Suggested fix for FND-187553

Add two P2MR rows whose leaf version 0xc0 script pushes a 48-byte key or a 66-byte key followed by OP_CHECKSIG, each spent with a non-empty one-byte signature and expecting success as an unknown key type.

## Suggested fix for FND-193687

Add relay tests for 48-byte and 66-byte keys in 0xc0 leaves with exactly 50 and 49 weight left, expecting the discourage error at 50 and the weight error at 49.
