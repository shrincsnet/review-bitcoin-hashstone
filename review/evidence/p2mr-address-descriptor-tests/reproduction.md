# Reproduction — Add addr() round-trip and getaddressinfo tests for P2MR outputs

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/script_standard_tests.cpp`

## Cited source locations

- `src/test/script_standard_tests.cpp:312-318` — FND-189368
- `src/test/script_tests.cpp:916-985` — FND-189368
- `test/functional/feature_p2mr.py:256-259` — FND-189368
- `src/rpc/rawtransaction.cpp:507-517` — FND-189368
- `src/script/descriptor.cpp:964-992` — FND-189368
- `test/functional/feature_p2mr.py:138-146` — FND-198969
- `test/functional/feature_p2mr.py:172-175` — FND-198969
- `test/functional/feature_p2mr.py:256-260` — FND-198969
- `src/test/script_standard_tests.cpp:311-318` — FND-198969
- `src/test/transaction_tests.cpp:1109-1127` — FND-198969
- `src/script/solver.cpp:170-180` — FND-198969
- `src/addresstype.cpp:93-101` — FND-198969
- `src/key_io.cpp:195-200` — FND-198969
- `src/wallet/scriptpubkeyman.cpp:966-970` — FND-198969
- `src/script/descriptor.cpp:1101-1109` — FND-198969
- `src/script/descriptor.cpp:1126-1134` — FND-198969
- `src/script/descriptor.cpp:2887-2894` — FND-198969

## Suggested fix for FND-189368

Parse one fixed addr() string. Compare the single expanded script byte for byte and compare the entire text from ToString, including the checksum. Use distinct program bytes so reversing their order changes the expected result.

## Suggested fix for FND-198969

Add a functional test using a descriptor wallet with private keys disabled. Query getaddressinfo for a fixed 32-byte bc1z address before import, then import addr() and raw() descriptors for that script and query again. Assert the 34-byte OP_2 scriptPubKey field, ismine false then true, solvable false, iswatchonly omitted and false under the deprecated option, and absent pubkey and embedded fields. Run the same two states with a 31-byte version-2 program.
