# Changes and sources — Tighten hashstone activation tests and add a submitpackage activation test

The activation test could pass for a node that updates mempool policy only on restart, and it does not verify the early spend's inclusion. No test submits a P2MR or 0xc2 package across activation. Add these assertions and a package test.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/mempool_hashstone_activation.py` | Check that the valid 0xc2 spend is allowed at H-1 before any restart, so the test no longer passes if the mempool only picks up the new rules on startup. | [FND-299528](https://shrincs.review/findings/FND-299528/) |
| `test/functional/mempool_hashstone_activation.py` | Keep the early spend's txid and the mined block, and assert the block is at height H-3 and contains that txid. | [FND-306087](https://shrincs.review/findings/FND-306087/) |
| `test/functional/mempool_hashstone_activation.py` | Add a submitpackage check with a parent spending a P2MR output via a 0xc0 leaf and a child spending it via a 0xc2 leaf: rejected under default policy before activation and at H-2, accepted at H-1, and mined in block H. | [FND-273611](https://shrincs.review/findings/FND-273611/) |