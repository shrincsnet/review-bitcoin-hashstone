# Recorded evidence — Count both stacks before appending the check script in the shared-stack fuzz target

Question: Should the tapscript_c2_shared_stack fuzz target count the altstack as well as the main stack before appending its check?

## FND-268025 — Shared-stack fuzz target aborts on valid scripts that fill the altstack

- Severity: **low** · Reviews: 4
- Full record: [FND-268025](https://shrincs.review/findings/FND-268025/)

The tapscript_c2_shared_stack fuzz target guards its appended check script only by main-stack size, so a valid script leaving 998 items on the altstack and one on the main stack, or 1,000 on the altstack, makes the check itself exceed the 1,000-element limit and trips the assertion.

### What is happening

This is not about SHRINCS itself, but about its test code. A valid
script can leave almost a thousand items on the altstack and one on the
main stack. The guard looks only at the main stack, so the check runs,
its own pushes cross the thousand-item limit, and the assertion aborts
on a script that did nothing wrong.

### Why it matters

A fuzzer that reaches such a script reports a crash in correct code.
Each false report stops the run and costs triage, and the inputs most
likely to be discarded are exactly the boundary scripts this target
exists to explore.
