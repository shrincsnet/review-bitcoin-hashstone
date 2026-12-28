# Changes and sources — Validate the JSON input index in pq_script_assets_tests before indexing

The test casts the JSON index to size_t and indexes mtx.vin and prevouts without a range check, so a malformed or edited row would cause undefined behaviour. Add a bounds check and apply the same guard to the older shared script-assets test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Read the index as a signed value and require it to be within [0, number of inputs) before casting, so a bad row fails with a message instead of indexing out of bounds. | [FND-187245](https://shrincs.review/findings/FND-187245/) |
| `src/test/script_assets_tests.cpp` | Apply the same guard, and make the prevouts/inputs size check fatal since prevouts[idx] is used right after it. | [FND-187245](https://shrincs.review/findings/FND-187245/) |