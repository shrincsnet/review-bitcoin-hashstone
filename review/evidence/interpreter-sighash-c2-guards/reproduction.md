# Reproduction — Harden SignatureHash against key_version misuse and a cross-sigversion cache hit

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`
- `src/test/sighash_tests.cpp`

## Cited source locations

- `src/script/interpreter.cpp:1603-1688` — FND-186932
- `src/script/interpreter.cpp:368-424` — FND-186932
- `src/script/interpreter.cpp:1855-1928` — FND-186932
- `src/script/interpreter.cpp:2131-2148` — FND-186932
- `src/script/interpreter.h:209-219` — FND-186932
- `src/script/interpreter.h:343-344` — FND-186932
- `src/script/sign.cpp:84-106` — FND-186932
- `src/script/interpreter.cpp:1598-1645` — FND-186932
- `bip-tapscript-c2.md:28-32` — FND-186932
- `bip-tapscript-c2.md:434-439` — FND-186932
- `src/test/script_tests.cpp:1700-1707` — FND-186932
- `src/script/interpreter.cpp:1694-1719` (`SigHashCache CacheIndex Load Store`) — FND-189226
- `src/script/interpreter.cpp:1722-1799` (`SignatureHash`) — FND-189226
- `src/script/interpreter.cpp:1831-1853` (`CheckECDSASignature`) — FND-189226
- `src/script/interpreter.h:274-291` (`SigHashCache`) — FND-189226
- `src/script/interpreter.h:209-216` (`SigVersion`) — FND-189226
- `src/script/interpreter.h:345-372` (`GenericTransactionSignatureChecker`) — FND-189226
- `bip-tapscript-c2.md:188-240` (`Signature check and signature message`) — FND-189226

## Suggested fix for FND-186932

Assert key_version == 0 when sigversion is SigVersion::TAPSCRIPT, before the signature message is written, as the reference implementation does.

## Suggested fix for FND-189226

Include the signature version in the cache key, or reject TAPSCRIPT_C2 in `SignatureHash` before the cache lookup.
