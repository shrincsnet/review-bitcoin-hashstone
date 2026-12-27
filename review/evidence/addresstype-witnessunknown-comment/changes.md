# Changes and sources — Document WITNESS_V2_P2MR in the WitnessUnknown destination comment

ExtractDestination maps WITNESS_V2_P2MR to WitnessUnknown{2, program}, but the header comment names only WITNESS_UNKNOWN. Update the comment to match the code.

| File | Reason | Findings |
| --- | --- | --- |
| `src/addresstype.h` | The WitnessUnknown line in the CTxDestination comment now names both TxoutType::WITNESS_UNKNOWN and TxoutType::WITNESS_V2_P2MR, matching ExtractDestination. | [FND-199233](https://shrincs.review/findings/FND-199233/) |