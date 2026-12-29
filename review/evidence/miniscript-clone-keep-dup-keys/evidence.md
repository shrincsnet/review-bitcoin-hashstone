# Recorded evidence — Preserve has_duplicate_keys when cloning miniscript nodes

Question: Should Node::Clone() copy has_duplicate_keys so cloned expressions keep their sanity result?

## FND-330130 — miniscript::Node<Key>::Clone() omits has_duplicate_keys, marking every cloned expression insane

- Severity: **low** · Reviews: 2
- Full record: [FND-330130](https://shrincs.review/findings/FND-330130/)

In bitcoin-hashstone/bitcoin 50004e9dcfe7, miniscript::Node<Key>::Clone() constructs nodes via a private NoDupCheck constructor that leaves has_duplicate_keys as std::nullopt, causing CheckDuplicateKey() and IsSane() to return false on every clone.

### What is happening

`Node<Key>::Clone()` (lines 572–585) reconstructs every node through the private `Clone()`-only constructor `Node(internal::NoDupCheck, ...)` (lines 613–615), which copies `m_script_ctx`, `fragment`, `subs`, `keys`, `data`, and `k` while omitting `has_duplicate_keys`. Every cloned node and subnode therefore resets to `has_duplicate_keys == std::nullopt`, causing `CheckDuplicateKey()` (line 1692), `IsSaneSubexpression()` (line 1698), and `IsSane()` (line 1701) to return `false` and `FindInsaneSub()` (lines 1621–1628) to flag sane leaves.

### Why it matters

Failing closed cannot admit an invalid spend. However, `has_duplicate_keys` is private and only written inside `DuplicateKeyCheck(ctx)`, so any caller or Tapscript extension inspecting `IsSane()`, `CheckDuplicateKey()`, or `FindInsaneSub()` on a `Clone()`d `P2WSH` or `TAPSCRIPT` AST receives a guaranteed false-negative sanity failure.
