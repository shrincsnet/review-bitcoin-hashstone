# Recorded evidence — Harden script-asset test harness: strict hex parsing, correct scriptSig comment, non-empty scriptSig vector, abort handling

Question: Should the script-asset harness reject malformed hex, document scriptSig handling accurately, include a non-empty scriptSig entry, and avoid hanging on a P-521 self-test abort?

## FND-189908 — Unchecked ParseHex turns malformed failure-vector hex into empty items silently

- Severity: **informational** · Reviews: 3
- Full record: [FND-189908](https://shrincs.review/findings/FND-189908/)

At the script-asset test loader lines 53 and 56, ParseHex without IsHex accepts malformed hex as an empty vector. Row c2/under still fails with the listed error when witness item 01 becomes an empty item, so the typo passes every assertion.

### What is happening

This concerns the test harness, not SHRINCS. A malformed hex typo replaces the whole scriptSig or witness item with empty bytes instead of failing the test. In failure row c2/under in the script-asset JSON, lines 435-454, witness item 0 is 01 and the expected error is Operation not valid with the current stack size. Replacing 01 with 0 or 0g makes ParseHex return an empty item, but OP_CHECKSIG at interpreter lines 1171-1176 still sees one stack item instead of two and returns the same error, so every assertion passes on the corrupted row. All 168 rows carry an empty scriptSig, so malformed scriptSig text is also accepted unchanged; every stored string is currently valid hex.

### Why it matters

A later or accidental edit to a failure row's witness or scriptSig hex can be silently accepted on rows where that element does not determine the listed error, hiding the corruption from the test suite. Consensus verification is unchanged.

## FND-191251 — Leaf-0xc2 vectors leave non-index scriptSig empty and the helper misstates it

- Severity: **informational** · Reviews: 5
- Full record: [FND-191251](https://shrincs.review/findings/FND-191251/)

All 168 entries of pq_script_assets.json have empty scriptSig on every input; the two two-input entries (index 1) fail SIGHASH_SINGLE, so 0xc2 independence from another input's scriptSig is untested. AssetDump and Verify preserve such scriptSig, contrary to the script_assets.py comment.

### What is happening

This concerns the node's test vectors and AssetDump, not SHRINCS itself. script_assets.py, lines 31-54, serializes every input's scriptSig, and the script-asset test C++ source, lines 49-63, replaces only the indexed input's scriptSig, so both preserve another input's scriptSig alike, contrary to lines 32-34. Yet all 168 entries of pq_script_assets.json have empty scriptSig on every input. Its only two two-input entries, lines 62-83 and 6741-6762, have index 1, P2TR prevouts, and SIGHASH_SINGLE without an output at that index, so they fail before hashing a signature message. No stored entry carries a non-empty scriptSig on another input.

### Why it matters

No current signature message reads scriptSig. A verifier changed to hash another input's scriptSig into the signature message, or a harness clearing or copying the wrong input's scriptSig, would pass every stored entry, which could change acceptance of a transaction mixing a legacy input with a leaf-0xc2 input.

## FND-196735 — Boost runner's default SIGABRT catch leaves the P-521 once_flag pending and blocks the next P521Verify

- Severity: **informational** · Reviews: 3
- Full record: [FND-196735](https://shrincs.review/findings/FND-196735/)

At b469e9c9, test_bitcoin run without --catch_system_error=no installs Boost.Test's SIGABRT handler, which siglongjmps out of std::call_once in P521Selftest. The once_flag stays in progress, and the next P521Verify in the same process blocks in pthread_once or call_once.

### What is happening

Boost.Test's execution monitor catches SIGABRT by default: execution_monitor.ipp, lines 880-884, siglongjmps out of the handler without unwinding C++ frames or running pthread_once's cleanup. A P-521 self-test failure inside std::call_once therefore leaves the once_flag in progress. unit_test_monitor.ipp, lines 57-63, rates the signal a system error, and framework.ipp, lines 740-744, continues to the next test case because it is not critical (unit_test_monitor.hpp, line 45). The next P521Verify calls std::call_once on that flag and blocks: libstdc++ delegates to pthread_once (mutex, lines 796-910) and glibc waits on a futex for a completion no thread can deliver (pthread_once.c, lines 95-112); libc++ waits on a condition variable while the state is pending (call_once.cpp, lines 38-72).

### Why it matters

Only a manual run of test_bitcoin without --catch_system_error=no is affected; ctest passes the flag and the process ends on the signal. A miscompiled P-521 library then becomes a hung test process instead of a failure, hiding the cause. No node path or consensus rule changes.
