# Recorded evidence — Remove quadratic and uncapped scans in joinpsbts and DataFromTransaction

Question: Should PartiallySignedTransaction::AddInput and DataFromTransaction avoid per-input linear scans and uncapped P2WSH multisig stack scans?

## FND-323294 — PartiallySignedTransaction::AddInput linear std::find_if scan causes O(N^2) CPU growth in joinpsbts

- Severity: **low** · Reviews: 2
- Full record: [FND-323294](https://shrincs.review/findings/FND-323294/)

In bitcoin-hashstone/bitcoin b469e9c9 (src/psbt.cpp L161-185), AddInput runs an O(N) std::find_if scan per joinpsbts input (O(N^2) comparisons; 3,955.77 ms = 98.7% of 4,006.73 ms at N=80,000, 4.27 MiB b64), and separately copies 30-field PSBTInput by value [psbtin] (O(N)).

### What is happening

`AddInput` runs an `O(N)` linear search over the contiguous `std::vector<PSBTInput> inputs` (`696 B` each) on each insertion, performing `N` linear searches totaling `N*(N-1)/2` predicate evaluations (`O(N^2)` comparisons, which drives the quadratic CPU growth). Independently, the lambda at `src/psbt.cpp:170` captures `[psbtin]` by value instead of `[&psbtin]`, deep-copying all 30 `PSBTInput` members (`src/psbt.h:281-324`, including private `m_psbt_version` at `L284` and `14` map/set containers: `13 std::map` + `1 std::set`) once per `AddInput` call (`O(N)` redundant closure copies, not per predicate evaluation).

### Why it matters

As a low-severity implementation defect with no plausible path to a broken security property on an authenticated RPC, yes. In our end-to-end `joinpsbts`-equivalent C++20 `-O2` pipeline at `N = 80,000` minimal inputs (`3,281.30 KiB` raw, `4.27 MiB` base64 — `7.5x` below `32 MiB`), `AddInput`'s linear scan takes `3,955.77 ms` (`98.7%` of the `4,006.73 ms` total vs `18.60 ms` decode and `32.37 ms` encode).

## FND-324189 — DataFromTransaction omits PrecomputedTransactionData and runs uncapped P2WSH multisig scans

- Severity: **low** · Reviews: 2
- Full record: [FND-324189](https://shrincs.review/findings/FND-324189/)

In bitcoin-hashstone/bitcoin (commit b469e9c9), DataFromTransaction omits PrecomputedTransactionData at L869/L1065 (txdata stays used at L1066/L1077) and scans uncapped P2WSH multisig stacks against <=20 pubkeys (1,563.79 vs 0.1725 ms at S=5,000).

### What is happening

Two defense-in-depth inefficiencies exist: (1) on P2WSH (unlike legacy P2SH via `EvalScript` at `L854`), `DataFromTransaction` never caps `stack.script.size()`, allowing up to `S * 20 * V` `CheckECDSASignature` calls when no signature matches; and (2) `DataFromTransaction` omits `PrecomputedTransactionData` at `L869`/`L1065`, so uncached BIP143 prevout/sequence hashing performs `O(N)` hashing per checked input.

### Why it matters

Yes, at `low` severity. Directly on synthetic prevouts, a `360,786 B` P2WSH `1-of-20` tx (`S = 5,000` invalid sigs) takes `1,563.79 ms` in `DataFromTransaction` vs `0.1725 ms` in `VerifyScript` (`STACK_SIZE`), and unmodified `SignTransaction` (empty keystore) grows superlinearly (`7.28` to `3,268.88 ms`, `N = 200..5,000`, not a clean `O(N^2)` fit). Authenticated RPC/prevout preconditions apply; no security or BIP-360 rule breaks.
