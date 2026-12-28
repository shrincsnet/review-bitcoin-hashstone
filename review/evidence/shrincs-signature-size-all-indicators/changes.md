# Changes and sources — Test SignatureSize for all 256 SHRINCS indicator bytes

Add a loop over all 256 indicator bytes asserting the 548 to 4615 window, the 5777 value at 255, and agreement with the BIP 363 field-sum formula. Add valid signatures at a few unsampled indicators.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | The signature_size test now checks SignatureSize for all 255 stateful indicators and the stateless one. Each value is compared with the BIP field sum computed in the test, so an error at an unsampled indicator such as 100 is caught. | [FND-201828](https://shrincs.review/findings/FND-201828/) |