# Reproduction — Make the PQ script assets test loader reject malformed hex and trailing bytes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/pq_script_assets_tests.cpp`

## Cited source locations

- `src/test/pq_script_assets_tests.cpp:81-93` (`pq_script_assets test loader`) — FND-375243

## Suggested fix for FND-375243

Store each decoded byte buffer via a checked hex parser, bind each stream reader to a local variable, and assert both that hex decoding succeeded and that the reader is empty after deserializing the transaction and each spent output.
