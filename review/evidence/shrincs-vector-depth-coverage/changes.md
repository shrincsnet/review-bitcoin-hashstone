# Changes and sources — Add SHRINCS vectors for depth 255 with empty context, leaf-index encodings 5-7 bytes, depths 33-39, and 49-byte keys

The depth-255 vectors use only a 17-byte context, which misses the 509-compression case. leaf_index_of_four_bytes inserts only 4 zero bytes and skips depths below 40, leaving 5-, 6- and 7-byte encodings and depths 33-39 untested. A valid signature paired with a 49-byte key is also never checked, so a less-than mutant survives.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Loop the wide-leaf-index check over one to four inserted zero bytes and lower the depth filter from 40 to 33, so 5-, 6-, 7- and 8-byte index encodings are all rejected. | [FND-286770](https://shrincs.review/findings/FND-286770/) |
| `src/test/shrincs_tests.cpp` | Add a negative check that a valid signature with the key extended to 49 bytes fails, next to the existing 47-byte check. | [FND-302464](https://shrincs.review/findings/FND-302464/) |