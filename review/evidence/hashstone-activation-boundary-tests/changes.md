# Changes and sources — Test both Hashstone script flags and mempool rejection at the activation boundary

No test sets HashstoneHeight and checks that both SCRIPT_VERIFY_P2MR and SCRIPT_VERIFY_TAPSCRIPT_C2 are absent at H-1 and present at H, nor asserts mempool reject reasons at tip H-1. Add a boundary test for both.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p521_tapscript.py` | In test_activation, add testmempoolaccept checks at tip H-2 (unknown leaf version) and tip H-1 (invalid P-521 signature size) for the garbage spend. Also add getdeploymentinfo checks with explicit block hashes asserting that both P2MR and TAPSCRIPT_C2 are absent at H-1 and present at H. | [FND-193907](https://shrincs.review/findings/FND-193907/) · [FND-192604](https://shrincs.review/findings/FND-192604/) |