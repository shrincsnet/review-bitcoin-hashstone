# Reproduction — Add 0xc2 vectors varying nVersion, nLockTime and key versions across inputs

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `bip-tapscript-c2/test-vectors.json:1-202` (`200 shared rows`) — FND-200415
- `src/test/data/pq_script_assets.json:1-7490` (`168 asset rows`) — FND-200415
- `src/script/interpreter.cpp:1638-1639` (`SignatureHashSchnorr`) — FND-200415
- `bip-tapscript-c2.md:227-234` (`Signature message`) — FND-200415
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1-1612` (`p2mr_spending transactions`) — FND-200415
- `test/functional/feature_tapscript_c2.py:175-206` (`spend / attempt_unmatched_single`) — FND-200415
- `bip-tapscript-c2.md:152-158` — FND-196791
- `bip-tapscript-c2.md:234-242` — FND-196791
- `bip-tapscript-c2.md:419-423` — FND-196791
- `bip-tapscript-c2/test-vectors.json:5` — FND-196791
- `bip-tapscript-c2/test-vectors.json:109` — FND-196791
- `src/test/data/pq_script_assets.json:62-83` — FND-196791
- `src/test/data/pq_script_assets.json:6741-6762` — FND-196791
- `src/script/interpreter.cpp:1611-1616` — FND-196791
- `src/script/interpreter.cpp:1640-1644` — FND-196791
- `src/script/interpreter.cpp:1677-1684` — FND-196791
- `test/functional/feature_tapscript_c2.py:202-214` — FND-196791
- `test/functional/feature_tapscript_c2.py:437-439` — FND-196791
- `test/functional/feature_p521_tapscript.py:210-214` — FND-196791
- `test/functional/feature_p521_tapscript.py:239-252` — FND-196791
- `test/functional/feature_p2mr.py:148-152` — FND-196791
- `test/functional/feature_p2mr.py:313-315` — FND-196791
- `test/functional/feature_p2mr.py:353-357` — FND-196791
- `test/functional/feature_p2mr.py:168-185` — FND-196791
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-196791

## Suggested fix for FND-200415

Add at least one 0xc2 spend vector whose transaction has a version other than 2 and a lock time other than 0, with its expected result, so both fields are fixed by a published case.

## Suggested fix for FND-196791

Add a two-input, one-output vector and functional test where input 0 spends a 0x04 P-521 leaf and input 1 spends a 0x03 SHRINCS leaf (and a 0x00 secp256k1 variant), both valid under SIGHASH_ALL or SIGHASH_DEFAULT, with matching signatures.
