# Changes and sources — Fix skipped-test crash in test_runner and extend mempool activation test to Taproot 0xc2

With --loglevel=ERROR a skipped test exits 77 without a stdout line, so the unguarded re.search(...).group(1) raises AttributeError. The mempool activation test only funds P2MR outputs and mines early, so Taproot 0xc2 policy at the boundary and mempool residency across activation are unchecked.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_runner.py` | Bind the skip-line match first and fall back to an empty reason so a skipped test no longer crashes the runner when the skip message is not on stdout. | [FND-307311](https://shrincs.review/findings/FND-307311/) |
| `test/functional/mempool_hashstone_activation.py` | Fund a Taproot output with 0xc0 and 0xc2 leaves, check its policy at H - 2 versus H - 1, and keep a valid spend of the fourth output in the mempool across an empty block H - 1 until it is confirmed in block H. | [FND-319698](https://shrincs.review/findings/FND-319698/) |