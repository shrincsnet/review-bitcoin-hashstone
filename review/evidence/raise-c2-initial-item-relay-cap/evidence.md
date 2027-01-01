# Recorded evidence — Raise the 0xc2 initial stack item relay cap from 5778 to 6000 bytes

Question: Should the standardness limit for 0xc2 initial stack items match the 6000-byte limit in consensus and the Wayscript spec, so valid 5779–6000 byte items are relayed?

## FND-357680 — The 0xc2 relay cap excludes initial items from 5779 through 6000 bytes

- Severity: **low** · Reviews: 1
- Full record: [FND-357680](https://shrincs.review/findings/FND-357680/)

IsWitnessStandard uses a 5778-byte policy cap for every 0xc2 initial stack item, while consensus and Wayscript allow 6000. Items of 5779 through 6000 bytes are valid in blocks but nonstandard; raising the policy constant to 6000 closes the gap.

### What is happening

This is about the node's relay policy, not the SHRINCS signature algorithm. The policy selects a separate constant for `0xc2` initial items, and that constant is 5,778 rather than 6,000. The comparison rejects an item only when its length is greater than the constant, so items through 5,778 bytes pass, but items from 5,779 through 6,000 bytes are nonstandard even though consensus accepts their size.

### Why it matters

A transaction using one of those larger initial items can be valid in a block yet fail ordinary mempool relay. This affects the complete range requested for Wayscript, including larger hybrid signatures and arbitrary initial elements. Existing signatures no larger than 5,778 bytes are unaffected, and this is not a consensus split or a signature-security failure.
