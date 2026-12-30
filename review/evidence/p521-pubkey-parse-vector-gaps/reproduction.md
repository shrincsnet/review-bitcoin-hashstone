# Reproduction — Add P-521 bad-key vectors for mod-p aliasing and x = p parsing

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/test/data/pq_script_assets.json` (`entries 144-145 (a reserved bit set) and 148-149 (x with no point)`) — FND-340943
- `src/secp521r1/p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-340943
- `src/test/data/p521_schnorr_vectors.json` (`rows 'public key reserved bit set' and 'public key x not on curve'`) — FND-340943
- `test/functional/feature_p521_tapscript.py:275-281` (`the bad-key attempts and the comment on a parser that lets the reserved bit through`) — FND-340943
- `src/test/data/pq_script_assets.json:7030-7152` (`Entries 146-147 (x = p, 0x01ff..ff) and 150-151 (x = 0, 0x00..00)`) — FND-341490
- `src/test/p521_tests.cpp:53-115` (`library_vectors (parse && verify on 19 rows; direct x = 0 parse at L68-74, no direct x = p check) an`) — FND-341490
- `src/test/data/p521_schnorr_vectors.json:1-21` (`19 P-521 Schnorr vectors including row 7 (pk x = p) and row 13 (R x = p)`) — FND-341490
- `src/script/p521.cpp:23-33` (`P521Verify returning secp521r1_ec_pubkey_parse && secp521r1_schnorrsig_verify`) — FND-341490
- `test/functional/test_framework/p521.py:79-95` (`decode_point: reserved mask 0x7e, 521-bit x extraction, x >= P check`) — FND-341490
- `src/secp521r1/p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed: 0x7e check and p521_fe_set_bytes_limit`) — FND-341490
- `src/secp521r1/p521/src/modules/schnorrsig/main_impl.h:104-131` (`secp521r1_schnorrsig_verify: parses R packed66, re-serializes P before challenge hash`) — FND-341490
- `src/script/interpreter.cpp:379-412` (`EvalChecksigTapscript: skips CheckP521Signature when sig is empty`) — FND-341490
- `src/script/interpreter.cpp:1884-1903` (`CheckP521Signature: maps any VerifyP521Signature false to SCRIPT_ERR_P521_SIG`) — FND-341490
- `test/functional/feature_p521_tapscript.py:91-105` (`badkey_p and zeropk setup (Python-only decode_point assertions)`) — FND-341490
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets replay harness comparing VerifyScript boolean and ScriptErrorString`) — FND-341490
- `bip-p521-schnorr.md:54-55` (`packed66 decode_point rule: fail if enc[0] & 0x7e != 0 or x >= p; all-zero decodes`) — FND-341490

## Suggested fix for FND-340943

Add an entry and a feature_p521_tapscript.py attempt whose key is the first key's x - 1 with 0x02 OR-ed into byte 0, signed by that key, expecting "Invalid P-521 signature", and the same Schnorr vector row. Add a unit check that secp521r1_ec_pubkey_parse refuses the x = 3 key, beside the check in p521_tests.cpp that x = 0 parses.

## Suggested fix for FND-341490

In `src/test/p521_tests.cpp` (`library_vectors`), add a direct `!secp521r1_ec_pubkey_parse` assertion for both `x = p` encodings (`0x01` and `0x81` followed by sixty-five `0xff` bytes), mirroring lines 69-74.
