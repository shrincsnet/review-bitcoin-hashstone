# Recorded evidence — Correct the -blockmaxweight option name in policy.h comment

Question: Should the policy.h comment name the real option `-blockmaxweight` and state its default?

## FND-296585 — Copying -maxblockweight from the mining comment stops startup

- Severity: **informational** · Reviews: 4
- Full record: [FND-296585](https://shrincs.review/findings/FND-296585/)

The Hashstone block_max_weight comment names -maxblockweight. The daemon accepts -blockmaxweight. Copying the comment into a startup command stops startup. In bitcoin.conf the same spelling without a dash is ignored with a warning.

### What is happening

This is a documentation error in the Hashstone node. The daemon registers and reads `-blockmaxweight`. It has no alias named `-maxblockweight`.

### Why it matters

A reader who copies `-maxblockweight=3000000` into a startup command gets an invalid parameter error. The daemon exits before it can use a default. In bitcoin.conf, `maxblockweight=3000000` produces a warning and the setting is ignored. With no other override, the limit stays at 4,000,000 weight units.
