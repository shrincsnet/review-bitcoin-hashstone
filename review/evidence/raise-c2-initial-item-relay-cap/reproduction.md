# Reproduction — Raise the 0xc2 initial stack item relay cap from 5778 to 6000 bytes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/policy/policy.cpp`
- `src/policy/policy.h`

## Cited source locations

- `src/policy/policy.cpp:324-365` (`IsWitnessStandard c2 initial-item policy`) — FND-357680
- `src/policy/policy.h:56-62` (`MAX_STANDARD_TAPSCRIPT_C2_STACK_ITEM_SIZE 5778`) — FND-357680
- `src/script/script.h:85-88` (`MAX_TAPSCRIPT_C2_ELEMENT_SIZE 6000`) — FND-357680
- `bip-wayscript.md:201-206` (`Wayscript initial-stack and push limits`) — FND-357680

## Suggested fix for FND-357680

Change only the `0xc2` standard initial-item constant from 5,778 to 6,000. Keep the existing loop over all initial items and the separate 80-byte limit for leaf version `0xc0`. Add relay checks at 5,778, 5,779 and 6,000 bytes, plus rejection at 6,001, on a P2MR `0xc2` spend. The 520-byte limit for inline pushes is a different rule and should remain unchanged.
