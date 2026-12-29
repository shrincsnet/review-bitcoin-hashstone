# Changes and sources — Gate PSBT finalization on deployment flags and set sighash_type only after checks pass

These RPCs verify against raw STANDARD_SCRIPT_VERIFY_FLAGS, so they can report complete:true for spends that cannot be broadcast before DEPLOYMENT_HASHSTONE is active. SignPSBTInput also writes input.sighash_type before the signature and witness checks, leaving a failed call with a poisoned input. Fix both in the PSBT code path.

| File | Reason | Findings |
| --- | --- | --- |
| `src/psbt.cpp` | Moved the input.sighash_type assignment in SignPSBTInput to just before FromSignatureData so early returns (sighash mismatch, missing witness signature) no longer leave the input modified. | [FND-323762](https://shrincs.review/findings/FND-323762/) |