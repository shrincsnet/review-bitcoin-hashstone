# Changes and sources — Add 0xc2 vectors for SHRINCS signature length and index-width boundaries

The 0xc2 vectors have no stateless SHRINCS rejections after the sigops-budget step and no stateful leaf depth between 16 and 21. This PR adds those rows so off-by-one length bugs and the 2-to-3-byte index width change are pinned.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Add SignatureSize rows for leaf depths 17-20 and 21 so a wrong 2-to-3-byte index-width switch is caught. | [FND-186324](https://shrincs.review/findings/FND-186324/) |
| `src/test/shrincs_tests.cpp` | Add a test that valid stateless signatures are rejected at S-1, S+1, S+2 and S+16 bytes and when corrupted. | [FND-189972](https://shrincs.review/findings/FND-189972/) |