# Changes and sources — Document sorted TapBranch hashing in BIP 360 Merkle listing

The BIP 360 listing is adapted from BIP 341 but omits the note that the smaller hash goes first, while the later text and the reference implementation do sort. Reading the listing literally yields wrong roots for 9 of 11 multi-leaf construction vectors. Add a clarifying sentence and a pointer to the normative text.

| File | Reason | Findings |
| --- | --- | --- |
| `bip-0360/merkle-tapbranch-ordering.md` | New note stating that each TapBranch sorts its two child hashes (smaller first) before hashing, and pointing to the normative section and implementations. | [FND-327766](https://shrincs.review/findings/FND-327766/) |