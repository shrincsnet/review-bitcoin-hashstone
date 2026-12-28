# Recorded evidence — Add a benchmark for repeated OP_EQUALVERIFY on distinct 6,000-byte items

Question: Should a verify_script benchmark time the worst-case repeated comparison of two separately stored 6,000-byte items in a 0xc2 leaf?

## FND-193148 — No test or benchmark times repeated OP_EQUALVERIFY on two distinct 6,000-byte items

- Severity: **informational** · Reviews: 3
- Full record: [FND-193148](https://shrincs.review/findings/FND-193148/)

The cited tree's only 0xc2 benchmark has no equality opcode, its committed vectors and functional leaves compare no two separate 6,000-byte items, and its large-item unit test reaches such compares only in an untimed random loop. The two-bytes-per-compare worst case is untested and untimed.

### What is happening

The cited Bitcoin tree contains no test or benchmark that repeats OP_EQUALVERIFY on two separately stored, equal 6,000-byte witness items and measures validation time. Functional equality leaves compare a hash result, a size value, or a copy (test/functional/feature_tapscript_c2.py lines 282-302); fixed vectors compare no two separate large items; the large-item unit test reaches such comparisons only in its untimed random loop (src/test/large_stack_item_tests lines 162-206).

### Why it matters

The expensive path is an implementation assumption, not a consensus rule (bip-tapscript-c2.md lines 259-274). Without a fixed timing regression, a change that loses the copy identity shortcut or vectorized comparison could pass every test while making the two-script-bytes-per-compare script a multi-second block.
