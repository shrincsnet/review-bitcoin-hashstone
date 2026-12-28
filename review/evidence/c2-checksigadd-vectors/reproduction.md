# Reproduction — Add 0xc2 OP_CHECKSIGADD vectors for wrong signatures and 6,000-byte inline keys

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2.md:73-80` (`Design: 2-of-3 across three schemes and fail-on-invalid termination rule`) — FND-189518
- `bip-tapscript-c2.md:176-216` (`OP_CHECKSIGADD semantics and signature check termination rule`) — FND-189518
- `bip-tapscript-c2/test-vectors.json:25-198` (`All 19 OP_CHECKSIGADD entries (23-25, 29, 43-45, 89, 95-96, 130-131, 190-196)`) — FND-189518
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1-1612` (`P2MR spending vectors (3 scriptPathSpending + 11 invalidSpending, zero OP_CHECKSIGADD)`) — FND-189518
- `src/test/data/pq_script_assets.json:955-976` (`Row 45 (c2/add2 2-of-2 invalid SHRINCS sig under OP_CHECKSIGADD); rows 99 (L3058-3079) and 156 (L723`) — FND-189518
- `src/test/pq_script_assets_tests.cpp:94-102` (`pq_script_assets test runner comparing verdict and ScriptErrorString`) — FND-189518
- `test/functional/feature_p521_tapscript.py:292-295` (`3-of-3 nofn OP_CHECKSIGADD attempts (valid and empty sig only)`) — FND-189518
- `test/functional/feature_tapscript_c2.py:429-435` (`2-of-2 add2 OP_CHECKSIGADD attempts`) — FND-189518
- `test/functional/feature_p2mr.py:212-222` (`0xc0 2-of-2 leaf OP_CHECKSIGADD attempts (0xc2 2-of-2 leaves at L307-370 are valid-only)`) — FND-189518
- `src/script/interpreter.cpp:1198-1215` (`OP_CHECKSIGADD returning false when EvalChecksig fails`) — FND-189518
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1-20` (`PR 3 Core vs rbitcoin interop results (153 cases; no k < n threshold or failing non-empty P-521 OP_C`) — FND-189518
- `bip-tapscript-c2.md:172-202` (`Signature opcodes and signature-check steps 1-4`) — FND-190634
- `bip-tapscript-c2.md:125-160` (`Push limit and public key type table`) — FND-190634
- `bip-tapscript-c2/test-vectors.json:1-202` (`All 200 draft spend vectors`) — FND-190634
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript`) — FND-190634
- `src/script/interpreter.cpp:1196-1214` (`OP_CHECKSIGADD operand selection and counter update`) — FND-190634
- `src/policy/policy.cpp:341-354` (`IsWitnessStandard ignores script and control block`) — FND-190634
- `src/policy/policy.h:118-131` (`STANDARD_SCRIPT_VERIFY_FLAGS including DISCOURAGE_UPGRADABLE_PUBKEYTYPE`) — FND-190634
- `test/functional/feature_tapscript_c2.py:93-289` (`LARGE=600, 49-byte unknown key, and unknownadd/unknown_false leaf definitions`) — FND-190634
- `test/functional/feature_tapscript_c2.py:384-391` (`Unknown key tests: 49-byte key, empty signature under CHECKSIG only, ADD with 600-byte signature`) — FND-190634
- `test/functional/feature_tapscript_c2.py:441-461` (`Large-element tests without OP_CHECKSIGADD`) — FND-190634
- `src/test/data/pq_script_assets.json:542-626` (`49-byte unknown key cases, including unknownadd`) — FND-190634
- `src/script/script.h:66-91` (`Validation weight constants and 6,000-byte element limit`) — FND-190634
- `bip-0363/impl/shrincs.py:1885-1942` (`shrincs_verify requires a 48-byte public key`) — FND-190634
- `doc/p2mr-pqc.md:71-99` (`Net-node first-byte key types and unknown-key semantics`) — FND-190634
- `src/script/interpreter.cpp:395-452` (`GetP2MRKeyType and EvalChecksigP2MR`) — FND-190634
- `p521/src/eckey_impl.h:55-79` (`Public-key parser accepted lengths`) — FND-190634
- `test/functional/feature_tapscript_c2.py:300-322` (`push_max, push_over and push4 definitions`) — FND-190634
- `src/test/data/pq_script_assets.json:1-7490` (`All 168 shared spend vectors`) — FND-190634

## Suggested fix for FND-189518

Add invalid 2-of-3 entries to test-vectors.json, pq_script_assets.json, and the functional tests with two valid signatures and one wrong non-empty signature under OP_CHECKSIGADD, covering 32-, 48-, and 66-byte keys.

## Suggested fix for FND-190634

Add two cases for both output types: start with counter 0, an empty signature and the 6,000-byte inline key, checking final counter 0; then use a 6,000-byte non-empty inline signature and check counter 1. Assert block-valid results and the relay error. Retain a 6,001-byte PUSH_SIZE boundary case beside them.
