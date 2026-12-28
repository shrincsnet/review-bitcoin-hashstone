# Reproduction — Add P-521 and SHRINCS overrides to DummySignatureChecker

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/sign.cpp`
- `src/test/script_tests.cpp`

## Cited source locations

- `src/script/sign.cpp:948-960` (`DummySignatureChecker and DUMMY_CHECKER`) — FND-188649
- `src/script/interpreter.h:296-320` (`BaseSignatureChecker (CheckP521Signature and CheckShrincsSignature defaults)`) — FND-188649
- `src/script/interpreter.cpp:378-424` (`EvalChecksigTapscript`) — FND-188649
- `src/policy/policy.h:102-118` (`MANDATORY_SCRIPT_VERIFY_FLAGS and STANDARD_SCRIPT_VERIFY_FLAGS`) — FND-188649

## Suggested fix for FND-188649

Override `CheckP521Signature` and `CheckShrincsSignature` in `DummySignatureChecker` (`src/script/sign.cpp`, lines 949-957) to return `sig.size() != 0`.
