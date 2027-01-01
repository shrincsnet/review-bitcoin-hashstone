# Recorded evidence — Make the PQ script assets test loader reject malformed hex and trailing bytes

Question: Should the pq_script_assets test loader fail on invalid hex or trailing bytes instead of silently accepting malformed fixtures?

## FND-375243 — pq_script_assets_tests.cpp SpanReader ignores trailing bytes on tx and prevouts

- Severity: **informational** · Reviews: 2
- Full record: [FND-375243](https://shrincs.review/findings/FND-375243/)

At hashstone b469e9c9, pq_script_assets_tests.cpp lines 84 and 88 deserialize tx and prevout hex via SpanReader without calling empty() or TryParseHex, so malformed fixtures with trailing garbage or invalid hex are silently accepted by the test loader.

### What is happening

Neither reader checks whether all input bytes were consumed, and the hex decoder never checks whether the input strings were strictly valid hexadecimal. Extra trailing bytes appended to a transaction or spent output fixture are silently ignored.

### Why it matters

This does not affect node consensus code, and existing valid fixtures decode as intended. However, if a vector generator later emits trailing garbage or corrupt hex in a transaction or prevout fixture, this harness accepts it while stricter external decoders reject the same row, masking fixture divergence.
