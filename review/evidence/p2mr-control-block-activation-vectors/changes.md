# Changes and sources — Add P2MR vectors for control-bit checks on 0xc2, deep paths under 0xc2/0xc4, and pre-activation acceptance

The control-bit error is tested only for a 0xc0 leaf, the 128-node limit only under 0xc0, and failing vectors are never rerun with their rules disabled. An implementation that special-cases leaf versions or applies P2MR checks before activation would pass the corpus. Add the missing rows and a replay check.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Every failing row is now also run with each rule it lists switched off, and must succeed. This proves malformed P2MR spends are accepted before activation. | [FND-186517](https://shrincs.review/findings/FND-186517/) |
| `test/functional/feature_p2mr.py` | PathTree takes a leaf version used in the leaf hash and the leaf entry. New rows cover 128-node (valid) and 129-node (invalid size) paths and a cleared control bit, under leaf versions 0xc2 and 0xc4. | [FND-187369](https://shrincs.review/findings/FND-187369/) · [FND-192083](https://shrincs.review/findings/FND-192083/) |