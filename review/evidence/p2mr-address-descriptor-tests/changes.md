# Changes and sources — Add addr() round-trip and getaddressinfo tests for P2MR outputs

Existing P2MR tests only go from script to address type or prefix. Nothing parses an addr() descriptor back into the original 34-byte script, checks the full checksummed descriptor text, or queries getaddressinfo. Add focused tests for both.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/script_standard_tests.cpp` | Adds a unit test that round-trips a witness v2 (P2MR) address through addr() parsing, script expansion and ToString with checksum, using distinct program bytes and a 31-byte version-2 control. | [FND-189368](https://shrincs.review/findings/FND-189368/) |