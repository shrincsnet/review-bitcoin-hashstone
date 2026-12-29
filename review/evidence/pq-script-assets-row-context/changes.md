# Changes and sources — Report the failing row when pq_script_assets decoding fails

The test reads each row's comment but uses it only in later check messages. A failure while decoding the transaction, a prevout or the index escapes with no row identification. Wrap the row body in the test framework's context mechanism.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Iterate rows by index and wrap each row's body in BOOST_TEST_CONTEXT with the row number and comment, so decoding and verification failures name the failing row. | [FND-291087](https://shrincs.review/findings/FND-291087/) |