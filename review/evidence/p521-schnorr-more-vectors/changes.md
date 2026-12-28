# Changes and sources — Add missing P-521 Schnorr vectors: key lengths, reserved bits, s high bits, secret key range, first-byte patterns, long messages

Extend gen_vectors.py, test-vectors.csv and differential.py with cases that pin public-key length, every reserved bit, s high bits, secret-key range, the 0x00/0x80 first-byte patterns and messages longer than 255 bytes. Today buggy verifiers such as those that mask bits, keep only the low length byte or check a subset of reserved bits pass all 23 rows.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | For every valid 32-byte-message vector, the bip_vectors test now also checks a 64-byte and a 133-byte key, each reserved bit set in the key and in R, and each high bit of s set. A verifier that checks only some of the reserved bits, accepts other key sizes, or masks s instead of range-checking it now fails. | [FND-191435](https://shrincs.review/findings/FND-191435/) · [FND-191669](https://shrincs.review/findings/FND-191669/) · [FND-193189](https://shrincs.review/findings/FND-193189/) |