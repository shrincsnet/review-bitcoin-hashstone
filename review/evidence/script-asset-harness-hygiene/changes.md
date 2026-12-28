# Changes and sources — Harden script-asset test harness: strict hex parsing, correct scriptSig comment, non-empty scriptSig vector, abort handling

A few small harness problems let corrupted or untested data pass silently: ParseHex turns typos into empty items, a comment misdescribes scriptSig handling, no vector has a non-empty scriptSig on another input, and Boost's default SIGABRT catch can hang test_bitcoin after a P-521 self-test failure.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Parse every hex field through a helper that requires valid hex, so a typo in a vector fails the test rather than becoming an empty item. | [FND-189908](https://shrincs.review/findings/FND-189908/) |
| `test/functional/test_framework/script_assets.py` | Correct the docstring: the serialized transaction keeps every input's scriptSig and only drops witnesses. | [FND-191251](https://shrincs.review/findings/FND-191251/) |
| `src/test/main.cpp` | Make test_bitcoin not catch SIGABRT by default so a failed P-521 self-test aborts instead of hanging a later test in the same process. | [FND-196735](https://shrincs.review/findings/FND-196735/) |