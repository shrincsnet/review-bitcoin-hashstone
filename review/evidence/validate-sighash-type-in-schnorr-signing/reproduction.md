# Reproduction — Reject out-of-range sighash_type in Schnorr signing

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/sign.cpp`
- `src/test/script_tests.cpp`

## Cited source locations

- `src/script/sign.h:34-36` (`SignOptions::sighash_type is int initialized to SIGHASH_DEFAULT`) — FND-368688
- `src/script/sign.cpp:103-105` (`ComputeSchnorrSignatureHash passes int m_options.sighash_type to SignatureHashSchnorr`) — FND-368688
- `src/script/sign.cpp:108-120` (`CreateSchnorrSig appends m_options.sighash_type whenever nonzero`) — FND-368688
- `src/script/interpreter.h:343-344` (`SignatureHashSchnorr hash_type parameter is uint8_t`) — FND-368688
- `src/script/interpreter.cpp:1631-1635` (`SignatureHashSchnorr accepts hash_type<=0x03 including 0x00 and hashes it`) — FND-368688
- `src/script/interpreter.cpp:1865-1873` (`CheckSchnorrSignature rejects 65-byte sig with explicit trailing 0x00`) — FND-368688
- `src/psbt.cpp:685-702` (`SignPSBTInput default/mismatch validation for in-tree PSBT callers`) — FND-368688

## Suggested fix for FND-368688

Validate `m_options.sighash_type` against the permitted one-byte values (or reject values outside the accepted set) inside `ComputeSchnorrSignatureHash` and `CreateSchnorrSig`, preferably storing the field as `uint8_t` or checking before the narrowing call and before `push_back`.
