# Reproduction — Remove quadratic and uncapped scans in joinpsbts and DataFromTransaction

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/psbt.cpp`

## Cited source locations

- `src/psbt.cpp:161-185` (`PartiallySignedTransaction::AddInput`) — FND-323294
- `src/psbt.h:281-324` (`PSBTInput`) — FND-323294
- `src/rpc/rawtransaction.cpp:1886-1967` (`joinpsbts`) — FND-323294
- `src/script/sign.cpp:852-923` (`DataFromTransaction`) — FND-324189
- `src/script/sign.cpp:1032-1077` (`SignTransaction`) — FND-324189
- `src/rpc/rawtransaction.cpp:652-710` (`combinerawtransaction`) — FND-324189

## Suggested fix for FND-323294

Capture `[&psbtin]` at `src/psbt.cpp:170` to eliminate the `O(N)` redundant closure copy, and replace the per-input linear scan in the merge path with an internal outpoint index or a batch-merge helper (`AddInputs` using `std::unordered_set<COutPoint, SaltedOutpointHasher>` + `inputs.reserve(...)`) that bypasses `AddInput`'s `O(N)` `std::find_if`, reducing duplicate checks to `O(N)`.

## Suggested fix for FND-324189

Forward `const PrecomputedTransactionData*` into `DataFromTransaction` from `SignTransaction` (`L1065`) and `combinerawtransaction`, and cap `stack.script.size()` (e.g., to `MAX_STACK_SIZE` or `num_pubkeys + 1`) before `src/script/sign.cpp:905-920`.
