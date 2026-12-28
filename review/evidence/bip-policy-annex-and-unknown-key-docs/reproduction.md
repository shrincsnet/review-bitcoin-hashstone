# Reproduction — Document annex and unknown-key relay policy in the 0xc2 BIP

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/policy/policy.cpp`
- `src/script/interpreter.cpp`

## Cited source locations

- `bip-tapscript-c2.md:188-205` (`Signature check steps 1-4`) — FND-195124
- `bip-tapscript-c2.md:456-468` (`Policy: unknown key types should be discouraged`) — FND-195124
- `src/script/interpreter.cpp:368-424` (`EvalChecksigTapscript`) — FND-195124
- `bip-tapscript-c2.md:456-468` — FND-196772
- `bip-0360.mediawiki:224-239` — FND-196772
- `src/policy/policy.cpp:329-362` — FND-196772
- `src/policy/policy.h:163-170` — FND-196772
- `src/validation.cpp:892-895` — FND-196772
- `test/functional/feature_p2mr.py:276-279` — FND-196772

## Suggested fix for FND-195124

Add one sentence to step 2 or to the Policy section stating that relay
policy discouragement of unknown key types applies even when the
signature is empty, so the key length is still examined for policy
purposes.

## Suggested fix for FND-196772

Add a Policy bullet stating that a P2MR annex is non-standard, as in Taproot, and revise the sentence that says the reference implementation does all three.
