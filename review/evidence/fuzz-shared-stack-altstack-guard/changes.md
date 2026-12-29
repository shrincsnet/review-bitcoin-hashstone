# Changes and sources — Count both stacks before appending the check script in the shared-stack fuzz target

The target only checks main-stack size, so a valid script leaving items on the altstack makes the appended check exceed the 1,000-element limit and trip an assertion. The PR counts both stacks, or clears the altstack, before appending.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/script.h` | Clarifies that MAX_STACK_SIZE covers the main stack plus the altstack, the rule the fuzz target's guard did not follow. | [FND-268025](https://shrincs.review/findings/FND-268025/) |