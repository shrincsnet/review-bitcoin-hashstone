# Reproduction — Document WITNESS_V2_P2MR in the WitnessUnknown destination comment

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/addresstype.h`

## Cited source locations

- `src/addresstype.h:129-142` (`CTxDestination variant comment; WitnessUnknown line 139`) — FND-199233
- `src/addresstype.cpp:48-110` (`ExtractDestination WITNESS_V2_P2MR and WITNESS_UNKNOWN cases`) — FND-199233

## Suggested fix for FND-199233

Update the WitnessUnknown line in the CTxDestination comment to name both `TxoutType::WITNESS_UNKNOWN` and `TxoutType::WITNESS_V2_P2MR` (with P2MR noted as using the generic witness-unknown address type), matching the implementation.
