# Changes and sources — Raise the 0xc2 initial stack item relay cap from 5778 to 6000 bytes

IsWitnessStandard caps each 0xc2 initial stack item at 5778 bytes, while consensus and the spec allow 6000. Items of 5779–6000 bytes are valid in blocks but nonstandard, so they cannot be relayed. The PR changes the policy constant to 6000 and adds boundary tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/policy/policy.h` | Raise the standard 0xc2 initial stack item size from 5778 to 6000 bytes to match consensus and the Wayscript spec, and document that link. | [FND-357680](https://shrincs.review/findings/FND-357680/) |
| `src/policy/policy.cpp` | Relax the compile-time check from equality to a lower bound so the larger cap still guarantees the largest SHRINCS signature relays. | [FND-357680](https://shrincs.review/findings/FND-357680/) |