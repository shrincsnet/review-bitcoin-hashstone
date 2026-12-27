# Recorded evidence — Reject unknown signed size before bumpfee fee-rate check

Question: Should bumpfee reject a negative (unknown) signed-size estimate before the fee-rate check instead of asserting or computing a huge fee?

## FND-197397 — bumpfee does not reject an unknown signed size before its fee-rate check

- Severity: **low** · Reviews: 4
- Full record: [FND-197397](https://shrincs.review/findings/FND-197397/)

When the wallet cannot size a signed input it reports the size as -1, and bumpfee with a fee rate passes that -1 into its fee-rate check: assertion builds abort, release builds compute an astronomical fee and refuse with a misleading message.

### What is happening

This is not about SHRINCS itself, but about the wallet code around it.
Nothing rejects or special-cases the -1 estimate before the fee-rate
check, so the check prices a fee for a size of -1 virtual bytes. In a
build where failed assumptions abort, the first such pricing aborts
the process. In a release build the arithmetic wraps to an
astronomical fee and the bump is refused with a misleading message.

### Why it matters

Only the wallet operator can trigger it, with an imported address
descriptor the wallet counts as its own but cannot solve, such as one
for a P2MR output, and an explicit fee rate. No funds move. The harm
is a self-inflicted abort in assertion builds and a confusing error
in release builds, instead of the clean not-solvable refusal the
wallet already returns on its other path.
