# Reproduction — Fix feature_tapscript_c2.py flake when a random BIP340 signature starts with 0xff

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `test/functional/feature_tapscript_c2.py:397-398` (`BIP340 signature from random sk on leaf 'single' (48-byte key), expected ERR_SIG_SIZE`) — FND-193477
- `test/functional/feature_tapscript_c2.py:241` (`sk = generate_privkey(), random each run`) — FND-193477
- `test/functional/feature_tapscript_c2.py:145-158` (`block_submit: the result must contain the expected error string`) — FND-193477
- `test/functional/feature_tapscript_c2.py:401-402` (`same leaf: 100 bytes 0x01 expect the size error, 100 bytes 0xff expect the weight error`) — FND-193477
- `src/script/interpreter.cpp:385-396` (`EvalChecksigTapscript: 750 if sig[0] == 255 else 160 for a 48-byte key, weight error below zero`) — FND-193477
- `src/script/interpreter.cpp:402-405` (`CheckShrincsSignature (size check at line 1914) runs only after the charge`) — FND-193477
- `src/script/interpreter.cpp:2145` (`budget = serialized witness size + VALIDATION_WEIGHT_OFFSET`) — FND-193477
- `bip-tapscript-c2.md:195-201` (`signature check step 3: charge 750 for a 48-byte key when sig[0] = 255, fail below zero, before the `) — FND-193477

## Suggested fix for FND-193477

Keep the signature from starting with 0xff: in the lambda at line 397, try aux values (the third argument of sign_schnorr) until sig[0] is not 0xff, or use a fixed 64-byte item whose first byte is not 0xff. A fixed sk alone is not enough: the signed message also changes each run.
