# Reproduction — Make bitcoinkernel depend on bitcoin_p521 in CMake

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/kernel/CMakeLists.txt`

## Cited source locations

- `src/kernel/CMakeLists.txt:1-136` (`bitcoinkernel target, private link list and missing bitcoin_p521 add_dependencies`) — FND-199934
- `src/CMakeLists.txt:55-100` (`bitcoin_consensus EXCLUDE_FROM_ALL and add_dependencies(bitcoin_consensus bitcoin_p521) with comment`) — FND-199934
- `src/crypto/p521/CMakeLists.txt:1-49` (`bitcoin_p521 OBJECT EXCLUDE_FROM_ALL target`) — FND-199934

## Suggested fix for FND-199934

Add `add_dependencies(bitcoinkernel bitcoin_p521)` beside the link list in `src/kernel/CMakeLists.txt`, mirroring the existing `bitcoin_consensus` guard (and keep it if the kernel target later becomes EXCLUDE_FROM_ALL).
