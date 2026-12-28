# Changes and sources — Fix feature_tapscript_c2.py flake when a random BIP340 signature starts with 0xff

The test expects a SHRINCS size error for a BIP340 signature produced from a random key. About 1 in 256 runs that signature starts with 0xff and is charged 750 against a 361 budget, so the node correctly returns the weight error and the test fails. The node is right and the test is flaky.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_tapscript_c2.py` | The BIP340 signature used against the 48-byte key is now chosen, by varying the aux data, so it never starts with 0xff. That removes the random weight-error collision with the expected size error. | [FND-193477](https://shrincs.review/findings/FND-193477/) |