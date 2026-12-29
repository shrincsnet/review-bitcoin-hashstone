# Changes and sources — Strengthen tapscript_c2 fuzz targets with mutation checks, deep-stack comparison, and annex witnesses

shrincs_verify never mutates or truncates a valid signature. The shared-stack target skips item comparison above 100 items and never builds an annex, so P2MR annex budget is unexercised. Extend both targets with deterministic seeds and assertions.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/fuzz/tapscript_c2.cpp` | Compare item sizes, hashes and order for result stacks above 100 items, skipping only when the check script would exceed the stack limit. | [FND-302424](https://shrincs.review/findings/FND-302424/) |