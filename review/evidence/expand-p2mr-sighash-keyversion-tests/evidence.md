# Recorded evidence — Add P2MR functional tests for sighash flags, multi-input spends, undefined hash types and mismatched key_version

Question: Should feature_p2mr.py exercise non-default sighash types, input_index > 0, undefined hash_type bytes and wrong key_version on P2MR 0xc0/0xc2 spends?

## FND-187608 — P2MR tests and shared vectors never exercise out-of-range SIGHASH_SINGLE

- Severity: **informational** · Reviews: 3
- Full record: [FND-187608](https://shrincs.review/findings/FND-187608/)

At PR 7 feature_p2mr.py signs every P2MR spend at hash type 0 and input index 0 on a one-input, one-output transaction, and all 16 p2mr rows in bip-tapscript-c2/test-vectors.json use index 0. A verifier that omitted the SIGHASH_SINGLE output bound would pass both while consensus rejects it.

### What is happening

This finding is about hashstone Bitcoin test coverage, not SHRINCS itself. No P2MR test drives the rejection of SIGHASH_SINGLE without a corresponding output: feature_p2mr.py never passes a SIGHASH flag, the sixteen P2MR rows of test-vectors.json all use input index 0 on one-input, one-output transactions, and the sibling 0xc2 Taproot test does build a two-input, one-output unmatched spend (feature_tapscript_c2.py, lines 202-214).

### Why it matters

A verifier that skipped the output-index bound would pass every P2MR functional case and shared P2MR test vector, because none creates an input index at or past the output count. The node's interpreter code itself returns false, so this is a detection gap in tests and vectors, not a consensus discrepancy.

## FND-187662 — No P2MR 0xc2 test or vector rejects another key_version

- Severity: **informational** · Reviews: 3
- Full record: [FND-187662](https://shrincs.review/findings/FND-187662/)

feature_p2mr.py signs 0xc2 SHRINCS with key_version 0x03 and P-521 with 0x04, never a mismatch. All three key_version-mismatch vectors are P2TR; Taproot tests try only 0 and 0x01. A verifier that also accepts P-521 over 0x03 or SHRINCS over 0x04 passes every pinned test and vector.

### What is happening

feature_p2mr.py never checks that a signature made with a different key_version is rejected. Its 0xc2 spends sign SHRINCS with 0x03 at line 301 and P-521 with 0x04 at lines 333, 355 and 367; its other P2MR 0xc2 negative cases change signature bytes, key bytes, hash type or weight, not key_version. All three vector rows that sign over a mismatched key_version spend Taproot version 1 outputs, and the Taproot functional tests use 0 and 0x01, never 0x03 or 0x04. A verifier that accepted both 0x03 and 0x04 for either new key type would pass every test and vector.

### Why it matters

Implementations of P2MR 0xc2 are not tested against the rule that separates the SHRINCS and P-521 signature domains. One that tolerates either value loses that separation and the test suite accepts it.

## FND-187846 — feature_p2mr.py hardcodes hash_type=0 and input_index=0, leaving other sighash flags and multi-input untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-187846](https://shrincs.review/findings/FND-187846/)

In bitcoin-hashstone/bitcoin PR 7, feature_p2mr.py is the only P2MR test and hardcodes 1-input transactions with hash_type=0 and input_index=0. Neither feature_p2mr.py nor pq_script_assets.json tests SIGHASH_ALL, SIGHASH_NONE, SIGHASH_SINGLE, SIGHASH_ANYONECANPAY, or input_index > 0.

### What is happening

This is about the Bitcoin Hashstone pull request 7 P2MR test suite, not the SHRINCS scheme. In `test/functional/feature_p2mr.py`, `P2MRTest.spend` (lines 148 to 152) builds only one-input, one-output transactions, and `P2MRTest.sighash` (lines 155 to 158) hardcodes `hash_type = 0` and `input_index = 0` for every signature. As a result, neither `feature_p2mr.py` nor any of the 36 P2MR vectors in `src/test/data/pq_script_assets.json` exercises `SIGHASH_ALL` (0x01), `SIGHASH_NONE`, `SIGHASH_SINGLE`, `SIGHASH_ANYONECANPAY`, or a multi-input P2MR spend at `input_index > 0`.

### Why it matters

Yes as a test-coverage gap, which is why the severity is informational. No consensus bug is shown, but multi-input precomputed transaction data and non-default sighash flag commitment are never exercised on any P2MR spend in the pull request's tests or script-asset vectors.

## FND-187634 — feature_p2mr.py never tests undefined hash_type bytes on P2MR 0xc0 or 0xc2 signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-187634](https://shrincs.review/findings/FND-187634/)

TaprootSignatureMsg accepts all 256 hash_type bytes while the node allows seven. feature_p2mr.py calls it only with hash_type 0 and has no P2MR 0xc0 or 0xc2 case expecting a hash-type rejection; feature_tapscript_c2.py tests 0x00 and 0x04 only on Taproot c2 leaves.

### What is happening

This is about the test suite, not the node signature hash rule. feature_p2mr.py never passes a non-default hash_type or appends an explicit or undefined byte to a P2MR 0xc0 or 0xc2 signature, so it has no attempt expecting a hash-type error on either leaf.

### Why it matters

P2MR 0xc0 runs Tapscript and P2MR 0xc2 runs the SHRINCS and P-521 rules; both use the shared hash-type check. A P2MR-path regression in that check or in explicit hash-type parsing would pass this file and its asset rows. The node rejects undefined bytes today, so this is missing coverage only.
