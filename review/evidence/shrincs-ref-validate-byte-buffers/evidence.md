# Recorded evidence — Validate byte-buffer parameters at entry in the SHRINCS Python reference

Question: Should the SHRINCS Python reference reject or normalize non-byte memoryview inputs before using len(), unpacking or concatenating them?

## FND-300114 — SHRINCS Python reference uses len() and 2-item unpack while concatenating full memoryview bytes

- Severity: **low** · Reviews: 4
- Full record: [FND-300114](https://shrincs.review/findings/FND-300114/)

In bip-0363/impl/shrincs.py and bitcoin-hashstone crypto/shrincs.py, len(ctx) and sf_structure unpacking count memoryview items while bytes concatenation copies all nbytes: non-byte ctx views misframe contexts or pass len(ctx)>255, and 1D multi-byte sf_structure views emit oversized secret keys.

### What is happening

Neither module promises arbitrary memory-view support, but Python does not enforce byte-string annotations at runtime. On C-contiguous multi-byte or multi-column memory views, length calls and two-item unpacking count top-level items while byte concatenation exports all underlying bytes. Consequently, a 16-item, 32-byte context view ending in the cross-component root matches a genuine signature's frame on a longer message; 1,020-byte context views pass the 255-byte check; signing emits non-interoperable signatures; and one-dimensional multi-byte tree-structure views emit oversized corrupted secret keys (for example, 88 bytes).

### Why it matters

Low-severity defensive input-validation and edge-case non-interoperability defect: item counts equal byte counts on documented plain byte strings and byte arrays, inspected functional-test helpers use plain byte literals or defaults, and the C++ consensus verifier operates on raw byte spans and never calls Python.
