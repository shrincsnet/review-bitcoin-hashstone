# Reproduction — Report accurate P-521 failure causes and log the self-test abort

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/p521.cpp`

## Cited source locations

- `src/script/interpreter.h:337-341` — FND-194609
- `src/script/interpreter.h:365-366` — FND-194609
- `src/script/interpreter.cpp:379-411` — FND-194609
- `src/script/interpreter.cpp:1520-1572` — FND-194609
- `src/script/interpreter.cpp:1590-1600` — FND-194609
- `src/script/interpreter.cpp:1621-1623` — FND-194609
- `src/script/interpreter.cpp:1884-1903` — FND-194609
- `src/script/interpreter.cpp:2131-2141` — FND-194609
- `src/script/interpreter.cpp:2189-2221` — FND-194609
- `src/script/script_error.cpp:110-113` — FND-194609
- `src/policy/policy.h:95-118` — FND-194609
- `src/script/sign.cpp:40-52` — FND-194609
- `src/script/sign.cpp:550-553` — FND-194609
- `src/script/sign.cpp:805-810` — FND-194609
- `src/script/sign.cpp:859-871` — FND-194609
- `src/script/sign.cpp:1032-1052` — FND-194609
- `src/script/sign.cpp:1054-1092` — FND-194609
- `src/rpc/rawtransaction.cpp:760-773` — FND-194609
- `src/rpc/rawtransaction.cpp:804-818` — FND-194609
- `src/rpc/rawtransaction.cpp:2138-2144` — FND-194609
- `src/psbt.cpp:552-584` — FND-194609
- `src/psbt.cpp:622-641` — FND-194609
- `src/wallet/feebumper.cpp:205-236` — FND-194609
- `src/validation.cpp:2017-2027` — FND-194609
- `src/validation.cpp:2085-2100` — FND-194609
- `src/script/sigcache.h:69-82` — FND-194609
- `src/script/p521.cpp:13-27` (`P521Selftest, P521Verify`) — FND-196019
- `src/secp521r1/src/util.h:114-118` (`secp256k1_default_error_callback_fn`) — FND-196019
- `src/secp521r1/p521/src/p521_impl.h:150-154` (`secp521r1_selftest`) — FND-196019
- `src/script/interpreter.cpp:1818-1821` (`VerifyP521Signature`) — FND-196019

## Suggested fix for FND-194609

Check precomputed data readiness before calling CheckP521Signature, or give missing data its own script error instead of the hash-type error, and have SignTransaction avoid verifying with an unready cache or report the missing-data cause. Keep the three signature checkers consistent.

## Suggested fix for FND-196019

Log the failure through the node's logger before the abort, for example by installing an error callback that records the message, or by logging in P521Selftest when the selftest fails.
