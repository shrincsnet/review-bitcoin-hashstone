# Changes and sources — Add bytes type check to waystone taproot_tree_helper

The helper in bip-waystone.md passes the script straight to ser_script with no type check. Lists fail late with a TypeError, and non-bytes buffer views can produce a mismatched CompactSize prefix. The PR adds the same isinstance(script, bytes) assertion used by the test framework.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/script.py` | Assert the leaf script is bytes before serializing it with a CompactSize prefix, mirroring the check in taproot_tree_helper so non-byte buffers cannot be hashed with a mismatched length. | [FND-397300](https://shrincs.review/findings/FND-397300/) |