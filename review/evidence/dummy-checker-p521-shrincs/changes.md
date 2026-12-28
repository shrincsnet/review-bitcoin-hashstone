# Changes and sources — Add P-521 and SHRINCS overrides to DummySignatureChecker

BaseSignatureChecker gained CheckP521Signature and CheckShrincsSignature, which return false without setting serror. DummySignatureChecker does not override them, so dummy-signature evaluation of 0xc2 leaves fails with an unset error. The PR adds the overrides and a test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sign.cpp` | DummySignatureChecker now overrides the P-521 and SHRINCS checks to accept any non-empty signature, like its ECDSA and Schnorr checks. | [FND-188649](https://shrincs.review/findings/FND-188649/) |
| `src/test/script_tests.cpp` | Adds a test that the dummy checker accepts non-empty and rejects empty P-521 and SHRINCS signatures. | [FND-188649](https://shrincs.review/findings/FND-188649/) |