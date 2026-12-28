# Changes and sources — Harden SignatureHash against key_version misuse and a cross-sigversion cache hit

After merging TAPSCRIPT and TAPSCRIPT_C2, the helper no longer asserts key_version == 0 for leaf 0xc0. SigHashCache is keyed only by hash type and scriptCode, so a WITNESS_V0 midstate can be returned to a TAPSCRIPT_C2 call. Neither is reachable from current callers, but both are defensive gaps on direct calls.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | Assert a zero key_version for plain tapscript signature messages, and bypass the shared sighash midstate cache for 0xc2 leaves. | [FND-186932](https://shrincs.review/findings/FND-186932/) · [FND-189226](https://shrincs.review/findings/FND-189226/) |
| `src/test/sighash_tests.cpp` | Add a test that reuses one cache across a segwit v0 call and a 0xc2 call and compares against uncached results. | [FND-189226](https://shrincs.review/findings/FND-189226/) |