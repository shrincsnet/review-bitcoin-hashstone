# Changes and sources — Add missing SHRINCS Verify cases: width-transition indicators, final auth node, checksum extremes

Several boundary positions in the stateless SHRINCS tests are never exercised, so an implementation that diverges only there would pass the suite. This PR adds a small set of malformed-input probes, byte-flip positions and valid vectors to close those gaps. No verifier defect is known.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Adds the eight width-transition indicators to the malformed-input sweep, plus an exact-size check (one byte short, exact, one byte long) at each so Verify parses the leaf index there. | [FND-187235](https://shrincs.review/findings/FND-187235/) |
| `src/test/shrincs_tests.cpp` | Adds fixed-position bit flips on valid stateless signatures: checksum chains 32-34 of all five layers and the top layer's final authentication node. Each flip must be rejected. | [FND-194034](https://shrincs.review/findings/FND-194034/) · [FND-202588](https://shrincs.review/findings/FND-202588/) |