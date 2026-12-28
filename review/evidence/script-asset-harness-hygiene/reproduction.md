# Reproduction — Harden script-asset test harness: strict hex parsing, correct scriptSig comment, non-empty scriptSig vector, abort handling

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/main.cpp`
- `src/test/pq_script_assets_tests.cpp`
- `test/functional/test_framework/script_assets.py`

## Cited source locations

- `src/test/pq_script_assets_tests.cpp:52-57` — FND-189908
- `src/test/pq_script_assets_tests.cpp:98-110` — FND-189908
- `src/test/data/pq_script_assets.json:435-454` — FND-189908
- `src/script/interpreter.cpp:1171-1176` — FND-189908
- `src/test/data/pq_script_assets.json:1-7490` — FND-191251
- `src/test/data/pq_script_assets.json:62-83` — FND-191251
- `src/test/data/pq_script_assets.json:6741-6762` — FND-191251
- `test/functional/test_framework/script_assets.py:31-54` — FND-191251
- `test/functional/feature_tapscript_c2.py:173-214` — FND-191251
- `bip-tapscript-c2.md:225-240` — FND-191251
- `bip-tapscript-c2.md:493-499` — FND-191251
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-191251
- `src/script/p521.cpp:13-25` (`P521Selftest std::once_flag and std::call_once; P521Verify call`) — FND-196735
- `src/test/CMakeLists.txt:203-206` (`add_boost_test add_test with --catch_system_error=no`) — FND-196735
- `src/test/p521_tests.cpp:52-58` (`p521_tests suite; library_vectors calls secp521r1_selftest`) — FND-196735
- `src/test/p521_tests.cpp:80-88` (`bip_vectors calls P521Verify`) — FND-196735
- `src/test/p521_tests.cpp:120-140` (`p521_signature_cache calls VerifyP521Signature`) — FND-196735
- `src/secp521r1/p521/src/p521_impl.h:150-154` (`secp521r1_selftest`) — FND-196735
- `src/secp521r1/src/util.h:114-118` (`secp256k1_default_error_callback_fn abort`) — FND-196735

## Suggested fix for FND-189908

Use TryParseHex or assert IsHex before ParseHex at lines 53 and 56 so malformed hex fails the test loudly.

## Suggested fix for FND-191251

Add a two-input entry whose other input carries a non-empty scriptSig and whose indexed input is a valid leaf-0xc2 spend, and correct script_assets.py, lines 32-34, to say serialization keeps every input's scriptSig and drops only witnesses.

## Suggested fix for FND-196735

Set the test binary's default (for example BOOST_TEST_DEFAULTS_TO_CORE_DUMP in src/test/main.cpp) or document --catch_system_error=no for every manual run.
