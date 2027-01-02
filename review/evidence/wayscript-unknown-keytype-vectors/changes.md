# Changes and sources — Add test vectors for all undefined key type bits in Wayscript

The spec treats any key type t with bit 0x04, 0x08, 0x10, 0x20 or 0x80 as unknown (cost 0), but the required vectors only name 0x00, 0x04 and 0x05 as undefined key types. This PR adds vectors for the remaining undefined bits, alone and combined with a component bit, so implementations with an incomplete mask fail the suite.

| File | Reason | Findings |
| --- | --- | --- |
| `bip-wayscript-unknown-keytype-vectors.md` | Lists vectors for undefined key type bits 0x08, 0x10, 0x20 and 0x80, alone and combined with a component bit, with the expected outcome of unknown key type, cost 0, accepted. | [FND-378984](https://shrincs.review/findings/FND-378984/) |