# Reproduction — Use current precomputed data when verifying and estimating PSBT inputs

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/node/psbt.cpp`

## Cited source locations

- `src/policy/policy.h:102-131` (`MANDATORY_SCRIPT_VERIFY_FLAGS and STANDARD_SCRIPT_VERIFY_FLAGS include P2MR and TAPSCRIPT_C2`) — FND-187690
- `src/psbt.cpp:290-302` (`PSBTInput::FillSignatureData marks a non-empty final witness complete`) — FND-187690
- `src/psbt.cpp:552-583` (`PSBTInputSignedAndVerified chooses checkers with or without txdata`) — FND-187690
- `src/psbt.cpp:643-733` (`SignPSBTInput early-success test, witness-only requirement, witness reset and INCOMPLETE return`) — FND-187690
- `src/script/sign.cpp:752-756` (`ProduceSignature returns immediately when sigdata.complete is already true`) — FND-187690
- `src/script/interpreter.cpp:1590-1600` (`HandleMissingData: FAIL returns false and ASSERT_FAIL asserts`) — FND-187690
- `src/script/interpreter.cpp:1856-1928` (`Schnorr, P-521 and SHRINCS signature checks guard txdata before SignatureHashSchnorr`) — FND-187690
- `src/script/interpreter.h:334-376` (`MissingDataBehavior and GenericTransactionSignatureChecker constructors`) — FND-187690
- `src/rpc/rawtransaction.cpp:1969-2064` (`analyzepsbt result fields and conditional emission of estimated_vsize and estimated_feerate`) — FND-187690
- `src/psbt.cpp:267-283` — FND-195747
- `src/psbt.cpp:552-584` — FND-195747
- `src/psbt.cpp:622-641` — FND-195747
- `src/psbt.cpp:760-795` — FND-195747
- `src/script/interpreter.cpp:1637-1648` — FND-195747
- `src/rpc/rawtransaction.cpp:201-217` — FND-195747
- `src/rpc/rawtransaction.cpp:2138-2144` — FND-195747
- `src/wallet/scriptpubkeyman.cpp:1462-1465` — FND-195747
- `src/policy/policy.h:102-118` — FND-195747

## Suggested fix for FND-187690

Pass the precomputed data already created at `src/node/psbt.cpp` line 35 to the estimation call at line 134, or avoid re-signing inputs already verified final. Add matched P-521 and SHRINCS cases with and without `non_witness_utxo`.

## Suggested fix for FND-195747

Recompute the cache from the current PSBT after signing managers and removal, before final verification. Also verify before removal or reject signer results that change unsigned fields or UTXOs, and compare both UTXO fields before clearing one.
