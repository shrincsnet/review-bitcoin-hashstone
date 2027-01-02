# Additional Wayscript test vectors: undefined key type bits

These cases are meant to be merged into the "required test vectors" list of
`bip-wayscript.md`, next to the existing examples that name key types 0x00,
0x04 and 0x05 as undefined.

The key types section makes any key type `t` with bit 0x04, 0x08, 0x10, 0x20
or 0x80 set an unknown key type. An unknown key type costs 0 and the check is
accepted. The existing examples only name 0x04, so an implementation whose
mask leaves out, for example, 0x80 would pass all of them and still reject a
spend that the text accepts.

Every case below uses non-empty `key_data`. The expected outcome for every
case is the same: the key type is unknown, it costs 0, and the check is
accepted.

## Each undefined bit on its own

| key type `t` | undefined bit set | expected outcome             |
|--------------|-------------------|------------------------------|
| 0x04         | 0x04              | unknown key type, cost 0, accepted |
| 0x08         | 0x08              | unknown key type, cost 0, accepted |
| 0x10         | 0x10              | unknown key type, cost 0, accepted |
| 0x20         | 0x20              | unknown key type, cost 0, accepted |
| 0x80         | 0x80              | unknown key type, cost 0, accepted |

## Each undefined bit combined with a component bit

These catch implementations that wrongly require a component bit to be absent,
or that only treat a key type as unknown when no component bit is set.

| key type `t` | undefined bit set | component bit set | expected outcome |
|--------------|-------------------|-------------------|------------------|
| 0x81         | 0x80              | 0x01              | unknown key type, cost 0, accepted |
| 0x05         | 0x04              | 0x01              | unknown key type, cost 0, accepted |
| 0x09         | 0x08              | 0x01              | unknown key type, cost 0, accepted |
| 0x11         | 0x10              | 0x01              | unknown key type, cost 0, accepted |
| 0x21         | 0x20              | 0x01              | unknown key type, cost 0, accepted |

## Notes for whoever merges this into the BIP

- Update any vector count or summary sentence that mentions how many required
  vectors there are.
- Re-check that the cross-references in the key types section, the signature
  opcode steps and the footnotes on bit 0x80 and on unknown key types still
  agree with these cases.
