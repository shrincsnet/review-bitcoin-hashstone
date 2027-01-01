# Changes and sources — Make the PQ script assets test loader reject malformed hex and trailing bytes

The loader deserializes transaction and prevout hex through SpanReader without checking that the hex decoded or that all bytes were consumed. A fixture with trailing garbage or invalid hex would pass silently. The PR adds checked hex parsing and end-of-stream assertions.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Decode fixture hex strictly and require each reader to be fully consumed so malformed or padded fixtures fail the test. | [FND-375243](https://shrincs.review/findings/FND-375243/) |