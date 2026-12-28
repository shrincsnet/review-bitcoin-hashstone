# Recorded evidence — Document annex and unknown-key relay policy in the 0xc2 BIP

Question: Should the 0xc2 Policy section state that a P2MR annex is non-standard and that unknown key lengths are policy-rejected even with an empty signature?

## FND-195124 — Tapscript c2 text does not say relay policy rejects unknown keys with empty signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-195124](https://shrincs.review/findings/FND-195124/)

Step 2 of bip-tapscript-c2.md returns unsatisfied for an empty signature and says the key is not examined further; neither the Rationale nor the Policy section states that relay policy still rejects an unknown key length in that case, as the reference implementation does.

### What is happening

Neither passage, nor the Rationale at lines 322 to 325, says what
happens when both apply at once: an empty signature with a key of
unknown type. The reference implementation still examines the key
length in that case and relay policy rejects the spend, even though
step 2 says the key is not examined further.

### Why it matters

Someone implementing relay policy from this document could apply the
discouragement only where step 4 applies, with a non-empty signature,
and relay a spend the reference implementation treats as non-standard.
Consensus validity is not affected either way.

## FND-196772 — Policy section omits that a P2MR annex is non-standard in the reference implementation

- Severity: **informational** · Reviews: 3
- Full record: [FND-196772](https://shrincs.review/findings/FND-196772/)

bip-tapscript-c2.md lines 456-468 list three relay rules and say the reference implementation does all three, but the node also rejects every P2MR spend with an annex as non-standard; a second implementation following only the texts could relay such 0xc2 spends.

### What is happening

The reference implementation at src/policy/policy[.]cpp, lines 329-353, applies one branch to Taproot and P2MR spends and returns non-standard for any witness of two or more elements whose last element starts with 0x50, before the leaf version is read. A P2MR 0xc2 spend with an annex is therefore non-standard, a fourth rule absent from the Policy list, and the document never states it. A second implementation following only the texts can relay annex-bearing P2MR 0xc2 spends that the reference implementation rejects.

### Why it matters

Implementers of a second node and relay operators can obtain different relay sets for valid annex-bearing P2MR spends. Consensus validity is unchanged.
