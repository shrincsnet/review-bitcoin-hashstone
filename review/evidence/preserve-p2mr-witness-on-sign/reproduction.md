# Reproduction — Preserve existing P2MR witnesses when signing transactions

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/sign.cpp`

## Cited source locations

- `src/script/sign.cpp:654-666` (`SignStep (WITNESS_V2_P2MR case)`) — FND-186001
- `src/script/sign.cpp:805-824` (`ProduceSignature (witness preservation and clear)`) — FND-186001
- `src/script/sign.cpp:860-876` (`DataFromTransaction (VerifyScript without txdata)`) — FND-186001
- `src/script/sign.cpp:1032-1093` (`SignTransaction (DataFromTransaction, ProduceSignature, UpdateInput, VerifyScript)`) — FND-186001
- `src/script/interpreter.cpp:1856-1928` (`GenericTransactionSignatureChecker::{CheckSchnorrSignature,CheckP521Signature,CheckShrincsSignature}`) — FND-186001
- `src/script/solver.cpp:170-173` (`Solver (TxoutType::WITNESS_V2_P2MR)`) — FND-186001
- `src/policy/policy.h:102-131` (`MANDATORY_SCRIPT_VERIFY_FLAGS and STANDARD_SCRIPT_VERIFY_FLAGS`) — FND-186001
- `src/rpc/rawtransaction.cpp:804-817` (`signrawtransactionwithkey`) — FND-186001
- `src/script/sign.cpp:860-874` (`DataFromTransaction: copies the witness (865), verifies with the four-argument checker that has no t`) — FND-197551
- `src/script/sign.cpp:805-823` (`ProduceSignature: only Taproot keeps an unsolved witness (805-810); 815 empties scriptWitness when n`) — FND-197551
- `src/script/sign.cpp:663-665` (`SignStep: WITNESS_V2_P2MR returns false (signing for P2MR not implemented)`) — FND-197551
- `src/script/sign.cpp:925-929` (`UpdateInput: writes scriptSig and scriptWitness back to the input`) — FND-197551
- `src/script/sign.cpp:752-754` (`ProduceSignature: returns at once when the data is already complete`) — FND-197551
- `src/script/interpreter.cpp:1874-1876` (`CheckSchnorrSignature: HandleMissingData when txdata is null (same at 1897 for P-521 and 1922 for SH`) — FND-197551
- `src/script/interpreter.cpp:1596-1597` (`HandleMissingData: MissingDataBehavior::FAIL returns false`) — FND-197551
- `src/script/interpreter.cpp:2222-2251` (`VerifyWitnessProgram P2MR branch: empty witness error (2225), leaf executed (2251)`) — FND-197551
- `src/script/sign.cpp:1065-1086` (`SignTransaction, for contrast: verifies after UpdateInput and records an input error`) — FND-197551
- `src/script/sign.h:84-133` — FND-196616
- `src/policy/policy.h:102-110` — FND-196616
- `src/wallet/scriptpubkeyman.h:137-390` — FND-196616
- `test/functional/test_runner.py:226-227` — FND-196616
- `test/functional/feature_p2mr.py:160-170` — FND-196616
- `test/functional/feature_taproot.py:1480-1531` — FND-196616
- `test/functional/feature_tapscript_c2.py:192-200` — FND-196616
- `test/functional/feature_p521_tapscript.py:197-208` — FND-196616

## Suggested fix for FND-186001

Include `TxoutType::WITNESS_V2_P2MR` alongside `TxoutType::WITNESS_V1_TAPROOT` at `src/script/sign.cpp` line 805 so non-P2SH P2MR inputs set `sigdata.witness = true` and retain pre-existing witnesses when `SignStep` returns false.

## Suggested fix for FND-197551

Let the shared signing code keep an existing P2MR witness it cannot replace, as it does for Taproot, or check the existing witness with the spent outputs. One such change in the shared code would also cover the other signing commands that lose the witness the same way.

## Suggested fix for FND-196616

Add a functional case for each of P2WPKH, P2WSH, Taproot key path, Taproot script path and P2MR that attaches a witness the signing provider cannot produce to one input, signs another input through the signing RPC, and asserts completion and byte-identical witness bytes.
