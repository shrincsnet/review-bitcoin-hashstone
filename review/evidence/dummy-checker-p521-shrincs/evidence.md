# Recorded evidence — Add P-521 and SHRINCS overrides to DummySignatureChecker

Question: Should DummySignatureChecker accept non-empty P-521 and SHRINCS signatures so that size and weight estimation works for 0xc2 leaves?

## FND-188649 — Hashstone DummySignatureChecker omits P-521 and SHRINCS checks, failing 0xc2 with unset serror

- Severity: **low** · Reviews: 3
- Full record: [FND-188649](https://shrincs.review/findings/FND-188649/)

In bitcoin-hashstone/bitcoin PR 7 (b469e9c9), BaseSignatureChecker adds virtual CheckP521Signature and CheckShrincsSignature (returning false without setting serror), overridden by transaction and deferring checkers, but omitted from DummySignatureChecker in src/script/sign.cpp.

### What is happening

This is an implementation omission in the Bitcoin Core signing helper, not a cryptographic flaw. `DummySignatureChecker` overrides only `CheckECDSASignature` and `CheckSchnorrSignature` (`sig.size() != 0`), omitting `CheckP521Signature` and `CheckShrincsSignature`. With `SCRIPT_VERIFY_TAPSCRIPT_C2` enabled in `STANDARD_SCRIPT_VERIFY_FLAGS` (`src/policy/policy.h`, lines 102-118), `VerifyScript` or `EvalScript` under `DUMMY_CHECKER` on a `0xc2` leaf accepts 32-byte keys but rejects non-empty SHRINCS and P-521 signatures, leaving `*serror` at `SCRIPT_ERR_UNKNOWN_ERROR`.

### Why it matters

Consensus and mempool validation use transaction checkers and are unaffected. In-tree `ProduceSignature` does not reach `0xc2` yet because `SignTaprootScript` rejects non-`0xc0` leaves and `SignStep` refuses P2MR. However, direct `DUMMY_CHECKER` callers and tests fail on `0xc2` SHRINCS and P-521 checks with an unset error code, and `ProduceSignature` weight estimation will break once `0xc2` signing is wired in.
