# Changes and sources — Correct the -blockmaxweight option name in policy.h comment

The comment names `-maxblockweight`, which the daemon rejects, so copying it into a startup command stops startup. Fix the name and document the 4,000,000 weight-unit default.

| File | Reason | Findings |
| --- | --- | --- |
| `src/policy/policy.h` | The comment already named -blockmaxweight correctly. It now also states that the limit defaults to 4,000,000 weight units (MAX_BLOCK_WEIGHT) when the caller and node configuration leave it unset. | [FND-296585](https://shrincs.review/findings/FND-296585/) |