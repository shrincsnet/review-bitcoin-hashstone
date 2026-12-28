# Recorded evidence — Fix feature_tapscript_c2.py flake when a random BIP340 signature starts with 0xff

Question: Should the 0xc2 functional test avoid generating a BIP340 signature that begins with 0xff, which makes the expected size error collide with the weight error?

## FND-193477 — feature_tapscript_c2.py fails about 1 run in 256: random BIP340 signature starting 0xff is charged 750 first

- Severity: **informational** · Reviews: 3
- Full record: [FND-193477](https://shrincs.review/findings/FND-193477/)

feature_tapscript_c2.py line 397 expects the SHRINCS size error for a BIP340 signature from a random key on a 48-byte key. If the signature starts with 0xff (about 2^-8 per run), a correct node charges 750 against a budget of 361 and returns the weight error. The node is correct; the test is wrong.

### What is happening

The test makes that signature with a key drawn at random each run. A BIP340 signature starts with the x-coordinate of a random-looking point, so about 1 run in 256 it starts with 0xff. The spend's budget is 361, less than 750. On those runs the node correctly stops at the weight check and returns the weight error, and the test's own assertion fails because it expects the size error.

### Why it matters

The node is correct and the test is wrong. About 0.4% of runs fail, roughly one in three over 100 runs, and the message points at a correct consensus rule. The run stops there, so the rest of the test does not run.
