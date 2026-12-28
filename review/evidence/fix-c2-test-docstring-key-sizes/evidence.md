# Recorded evidence — Correct feature_tapscript_c2.py docstring to list 66-byte P-521 keys as known

Question: Should the 0xc2 test docstring list 66-byte keys as P-521 (key_version 0x04) instead of implying only 32 and 48 bytes are known?

## FND-197220 — The 0xc2 test docstring calls 66-byte P-521 keys unknown

- Severity: **informational** · Reviews: 3
- Full record: [FND-197220](https://shrincs.review/findings/FND-197220/)

The 0xc2 functional test describes only 32 and 48 bytes as known key sizes. The draft assigns 66 bytes to P-521. The sibling P-521 test and the node agree with the draft.

### What is happening

The key-size table in bip-tapscript-c2.md lists a third size. A 66-byte key selects P-521 and key version 0x04. The node and the separate P-521 test agree with the table. The same size stays unknown in the older leaf version 0xc0.

### Why it matters

Yes, for someone writing a test from this description. With a nonempty signature, the draft charges 201 units for the 66-byte case. Following the comment would lead the reader to expect the 50 units charged for an unknown type. This is a documentation error. The node already selects the right type.
