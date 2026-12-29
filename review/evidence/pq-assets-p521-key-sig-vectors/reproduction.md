# Reproduction — Add cross-key-type, zero-half, annex+codeseparator and P2MR malformed-key P-521 vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json:1-7490` (`all 168 script-asset entries; cross-type failure rows 33 (L689-709), 34 (L710-730), 138 (L6868-6888)`) — FND-269893
- `src/script/interpreter.cpp:378-421` (`EvalChecksigTapscript: key-length scheme dispatch (shrincs_key L379, p521_key L380, branches L398-42`) — FND-269893
- `src/script/interpreter.cpp:1884-1928` (`CheckP521Signature size gate L1889; CheckShrincsSignature size gate L1913-1914`) — FND-269893
- `src/test/pq_script_assets_tests.cpp:98-110` (`VerifyScript boolean and exact ScriptErrorString equality for each failure entry`) — FND-269893
- `src/script/script_error.cpp:104-111` (`ScriptErrorString: Invalid SHRINCS signature size (L104-105), Invalid P-521 signature size (L110-111`) — FND-269893
- `src/crypto/shrincs.h:24-32` (`PUBKEY_SIZE 48, STATEFUL_SIGNATURE_SIZE_MIN 548, MAX 4615, STATELESS_SIGNATURE_SIZE 5777`) — FND-269893
- `src/crypto/shrincs.cpp:335-340` (`SignatureSize(indicator): 5777 for 255, else the stateful length 548..4615`) — FND-269893
- `test/functional/feature_tapscript_c2.py:393-398` (`The key alone selects the scheme: 32-byte key with valid BIP340 and with a SHRINCS signature; 48-byt`) — FND-269893
- `test/functional/feature_p521_tapscript.py:262-268` (`66-byte key: altered s, 131-byte, 134-byte and BIP340 signature cases`) — FND-269893
- `test/functional/feature_p2mr.py:294-369` (`P2MR 0xc2 leaves for 48-byte SHRINCS keys (L294-319) and 66-byte P-521 keys (L327-369), own-type sig`) — FND-269893
- `src/test/shrincs_tests.cpp:78-79` (`reference_vectors: 47-byte key slice only`) — FND-269893
- `contrib/hashstone-vectors/results/p521-2026-12-21.json:1-1691` (`153 shared interop cases; no 48-byte, 66-byte or BIP340 case name`) — FND-269893
- `contrib/hashstone-vectors/results/2026-12-21.json:1-728` (`104 shared interop cases; no 48-byte, 66-byte or BIP340 case name`) — FND-269893
- `src/test/data/pq_script_assets.json:6812-6895` — FND-287332
- `src/test/data/pq_script_assets.json:1-7490` — FND-287332
- `src/script/interpreter.cpp:378-397` — FND-287332
- `src/script/interpreter.cpp:408-410` — FND-287332
- `src/script/interpreter.cpp:1884-1902` — FND-287332
- `src/script/p521.cpp:23-33` — FND-287332
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:104-130` — FND-287332
- `src/secp521r1/p521/src/scalar_impl.h:209-232` — FND-287332
- `test/functional/feature_p521_tapscript.py:258-266` — FND-287332
- `test/functional/feature_p521_tapscript.py:296-309` — FND-287332
- `test/functional/feature_p2mr.py:340-341` — FND-287332
- `test/functional/feature_tapscript_c2.py:400-402` — FND-287332
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-287332
- `bip-tapscript-c2.md:188-223` — FND-287332
- `bip-tapscript-c2.md:251-252` — FND-287332
- `bip-p521-schnorr.md:100-106` — FND-287332
- `src/test/data/pq_script_assets.json:7181-7214` (`rows 153-154 P-521 OP_CODESEPARATOR success and failure, annex-free`) — FND-287204
- `src/test/data/pq_script_assets.json:7393-7449` (`rows 163-165 P-521 annex success and failure, no OP_CODESEPARATOR`) — FND-287204
- `src/script/interpreter.cpp:1650-1684` (`SignatureHashSchnorr: spend_type annex bit, annex hash, tapleaf hash, key_version, codeseparator_pos`) — FND-287204
- `src/script/interpreter.cpp:1884-1902` (`CheckP521Signature returns SCRIPT_ERR_P521_SIG on VerifyP521Signature failure`) — FND-287204
- `test/functional/feature_p521_tapscript.py:287-315` (`codesep attempts without annex; annex attempts without OP_CODESEPARATOR`) — FND-287204
- `src/test/data/pq_script_assets.json:3080-3317` — FND-291900
- `src/test/data/pq_script_assets.json:6989-7173` — FND-291900
- `src/test/pq_script_assets_tests.cpp:75-122` — FND-291900
- `src/script/interpreter.cpp:378-411` — FND-291900
- `src/script/interpreter.cpp:1884-1903` — FND-291900
- `src/script/interpreter.cpp:2133-2148` — FND-291900
- `src/script/interpreter.cpp:2222-2251` — FND-291900
- `src/script/p521.cpp:23-33` — FND-291900
- `src/script/interpreter.h:258-268` — FND-291900
- `src/script/script.h:69-72` — FND-291900
- `src/secp521r1/p521/src/eckey_impl.h:23-39` — FND-291900
- `src/secp521r1/p521/src/group_impl.h:292-305` — FND-291900
- `src/secp521r1/p521/src/field_9x58_impl.h:280-290` — FND-291900
- `test/functional/feature_p2mr.py:327-369` — FND-291900
- `test/functional/feature_p521_tapscript.py:91-124` — FND-291900
- `test/functional/feature_p521_tapscript.py:275-286` — FND-291900
- `src/test/data/p521_schnorr_vectors.json:7-10` — FND-291900
- `src/test/data/p521_schnorr_vectors.json:19` — FND-291900

## Suggested fix for FND-269893

Add to both vector files a 48-byte key with a 132- and 133-byte P-521 signature expecting "Invalid SHRINCS signature size", and a 66-byte key with stateful (548-byte) and stateless (5,777-byte) SHRINCS signatures expecting "Invalid P-521 signature size"; add matching functional and unit cases.

## Suggested fix for FND-287332

Add a multi-check P-521 row whose last check is a 132-byte signature with r all zero and whose 201 debit makes the budget negative, plus a sibling with s all zero, both expecting the validation-weight error. Add a 0-budget companion with an invalid last signature to pin that charging precedes verification failure.

## Suggested fix for FND-287204

Add a success row for a P-521 leaf `[OP_CODESEPARATOR, key, OP_CHECKSIG]` with
witness `[sig, script, control, 0x50 annex]` committing to both, plus two
failure rows signed as if no annex or no separator, expecting
`SCRIPT_ERR_P521_SIG`.

## Suggested fix for FND-291900

Add P2MR rows whose leaf version 0xc2 script pushes each of the five key classes followed by OP_CHECKSIG. Each class needs an empty-signature row and a non-empty-signature row with the recorded error, matching the existing P2TR rows.
