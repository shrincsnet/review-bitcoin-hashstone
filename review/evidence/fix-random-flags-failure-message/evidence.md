# Recorded evidence — Print flags value in random-flag transaction test failure message

Question: Should the random-flag failure path in transaction_tests.cpp print the integer flags value instead of the map entry name?

## FND-338479 — Random-flag failure message prints the loop entry name, not the flags value

- Severity: **informational** · Reviews: 2
- Full record: [FND-338479](https://shrincs.review/findings/FND-338479/)

At b469e9c9 transaction_tests.cpp line 326 prints the map entry name in the random-combination failure path, while line 324 draws flags independently; TAPSCRIPT_C2 bit 22 cannot be reconstructed from the message, unlike tx_valid line 235 which prints flags.as_int().

### What is happening

The printed name is the loop's iteration key, not an input to the random combination at line 324; FillFlags only adds WITNESS and P2SH. The valid-transaction loop at lines 225-236 prints the integer flags value instead. The TAPSCRIPT_C2 bit passed to CheckTxScripts is the row's parsed bit OR the unlogged random bit 22, so the message alone cannot reconstruct it; naming TAPSCRIPT_C2 does not imply that bit was set.

### Why it matters

On a random-flag failure, the report conflates the loop entry with the tested configuration, so a maintainer cannot tell whether TAPSCRIPT_C2 was included or reproduce the draw. Transaction verdicts and consensus are unaffected.
