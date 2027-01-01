# Reproduction — Add missing SHRINCS sighash, vout, annex and unknown-key CHECKSIGADD vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/data/pq_script_assets.json`

## Cited source locations

- `src/test/data/pq_script_assets.json:2952-3014` (`P2MR annex rows 94-95 (bare 0x50, leaf 0xc0) and row 96 (0x5001, unexecuted leaf 0xc4)`) — FND-359080
- `src/test/data/pq_script_assets.json:6477-6496` (`Row 119 p2mr/short two-element witness ending in bare 0x50`) — FND-359080
- `src/test/data/pq_script_assets.json:7343-7449` (`P2TR leaf-0xc2 annex rows 161-164 (0x50 plus 39 or 40 zero bytes) and row 165 (no annex)`) — FND-359080
- `src/script/interpreter.cpp:380-412` (`EvalChecksigTapscript per-check weight deduction before CheckP521Signature`) — FND-359080
- `src/script/interpreter.cpp:1650-1665` (`SignatureHashSchnorr annex presence flag and m_annex_hash commitment`) — FND-359080
- `src/script/interpreter.cpp:2131-2148` (`ExecuteTapleaf returning success without script execution for unknown leaf 0xc4`) — FND-359080
- `src/script/interpreter.cpp:2189-2252` (`VerifyWitnessProgram P2TR and P2MR annex extraction and hashing`) — FND-359080
- `test/functional/feature_p521_tapscript.py:63-63` (`ANNEX = b'\x50' + bytes(40) all-zero payload constant`) — FND-359080
- `test/functional/feature_p521_tapscript.py:147-149` (`padded(n) leaf script executing three sequential P-521 checks in rows 161-162`) — FND-359080
- `test/functional/feature_p521_tapscript.py:304-315` (`Generator emitting annex rows 161-165 using only ANNEX and ANNEX[:-1]`) — FND-359080
- `test/functional/feature_p2mr.py:203-209` (`Generator emitting bare 0x50 for leaf 0xc0 (rows 94-95) and 0x5001 only for leaf 0xc4 (row 96)`) — FND-359080
- `src/test/pq_script_assets_tests.cpp:75-122` (`Boost test replaying all 168 pq_script_assets.json rows`) — FND-359080
- `bip-tapscript-c2/test-vectors.json:138-142` (`Mirrored annex rows 136-139 (0x50 plus 39 or 40 zero bytes) and 140 (no annex)`) — FND-359080
- `src/test/data/pq_script_assets.json:1-7490` (`tx field of all 168 rows; the largest vout, 44, is in row 165 at line 7430`) — FND-366614
- `src/script/interpreter.cpp:1463-1472` (`GetPrevoutsSHA256`) — FND-366614
- `src/script/interpreter.cpp:1640-1661` (`SignatureHashSchnorr: hash of all prevouts, or this prevout under SIGHASH_ANYONECANPAY`) — FND-366614
- `src/test/pq_script_assets_tests.cpp:69-122` (`pq_script_assets`) — FND-366614
- `test/functional/feature_tapscript_c2.py:162-171` (`TapscriptC2Test.fund`) — FND-366614
- `bip-tapscript-c2.md:225-241` (`Signature message`) — FND-366614
- `bip-tapscript-c2/test-vectors.json` (`tx field of all 200 rows`) — FND-366614
- `src/test/data/pq_script_assets.json:9-112` (`rows 0-5: SHRINCS signatures with no hash-type byte, explicit 0x01, explicit 0x03, and the rejected `) — FND-369834
- `src/test/data/pq_script_assets.json:6544-6665` (`rows 122-128: P-521 signatures over every valid hash type, plus rejected 0x00, 0x04, 0x80, 0xff`) — FND-369834
- `src/script/interpreter.cpp:1631-1634` (`SignatureHashSchnorr: hash types 0x01-0x03 and 0x81-0x83 accepted`) — FND-369834
- `src/script/interpreter.cpp:1640-1675` (`digest content depends on hash type: input-set hashes omitted for NONE, current input serialized for`) — FND-369834
- `src/script/interpreter.cpp:1906-1928` (`CheckShrincsSignature: optional hash-type byte, explicit 0x00 rejected, SignatureHashSchnorr with ke`) — FND-369834
- `src/test/pq_script_assets_tests.cpp:79` (`the test reads json_tests::pq_script_assets and nothing else`) — FND-369834
- `src/crypto/shrincs.cpp:335-341` (`SignatureSize: fixed length from the indicator byte, used to locate an appended hash-type byte`) — FND-369834
- `bip-tapscript-c2.md:508-510` (`the c2 vector group is described as covering each hash type`) — FND-369834
- `bip-tapscript-c2/test-vectors.json:182-186` (`SHRINCS signatures over hash types 0x02, 0x81, 0x82, 0x83, and the rejected 0x80`) — FND-369834
- `src/test/data/pq_script_assets.json:594-625` (`c2/unknown_false (row 28) and c2/unknownadd (row 29)`) — FND-375244

## Suggested fix for FND-359080

Replace the all-zero annex constant in feature_p521_tapscript.py line 63 with an asymmetric non-zero 41-byte sequence and add a signed multi-byte non-zero annex pair, then regenerate both vector files.

## Suggested fix for FND-366614

Add a valid spend whose vout is at least 256 with different byte values, such as 0x0201, under the default hash type, and another under SIGHASH_ANYONECANPAY, which hashes the outpoint in a separate step. A vout above 65535, such as 0x010203, would also cover 16-bit storage.

## Suggested fix for FND-369834

Add SHRINCS rows mirroring the P-521 run: valid signatures over types 0x02, 0x81, 0x82, 0x83 and rejected 0x80, 0xff, as the reference vectors do.

## Suggested fix for FND-375244

Add a `c2/unknownadd_empty` fixture row pairing a 49-byte unknown-type public key with an empty signature and `OP_CHECKSIGADD`, asserting that the counter remains 0 (either matching `OP_0` or failing `OP_1`).
