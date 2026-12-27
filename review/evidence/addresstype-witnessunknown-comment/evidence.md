# Recorded evidence — Document WITNESS_V2_P2MR in the WitnessUnknown destination comment

Question: Should the CTxDestination comment say WitnessUnknown also represents WITNESS_V2_P2MR outputs?

## FND-199233 — WitnessUnknown comment omits the WITNESS_V2_P2MR destination

- Severity: **informational** · Reviews: 4
- Full record: [FND-199233](https://shrincs.review/findings/FND-199233/)

addresstype.h line 139 lists WitnessUnknown only for TxoutType::WITNESS_UNKNOWN, while ExtractDestination maps WITNESS_V2_P2MR to WitnessUnknown{2, program} at addresstype.cpp lines 93-98. The header comment should name both enumerators.

### What is happening

In addresstype.cpp lines 93-98, ExtractDestination handles TxoutType::WITNESS_V2_P2MR by constructing `WitnessUnknown{2, vSolutions[0]}` and returning true. Lines 99-102 handle WITNESS_UNKNOWN with the generic WitnessUnknown constructor. The header comment therefore omits that WitnessUnknown is also the destination type for WITNESS_V2_P2MR.

### Why it matters

A reader of the header alone can conclude that a WitnessUnknown destination always comes from an unrecognized witness version, even though ExtractDestination uses the same variant for recognized P2MR outputs. Runtime behavior and address encoding are unaffected; this is a documentation clarity defect.
