# Reproduction — Preserve has_duplicate_keys when cloning miniscript nodes

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/miniscript.h`
- `src/test/miniscript_tests.cpp`

## Cited source locations

- `src/script/miniscript.h:572-585` (`miniscript::Node<Key>::Clone reconstructing nodes via internal::NoDupCheck without copying has_dupli`) — FND-330130
- `src/script/miniscript.h:604-615` (`has_duplicate_keys declaration and private Clone()-only NoDupCheck constructor omitting has_duplicat`) — FND-330130
- `src/script/miniscript.h:1621-1628` (`miniscript::Node<Key>::FindInsaneSub returning the first subnode failing IsSaneSubexpression`) — FND-330130
- `src/script/miniscript.h:1691-1702` (`CheckDuplicateKey, IsSaneSubexpression, and IsSane requiring has_duplicate_keys == false`) — FND-330130
- `src/script/miniscript.h:1732-1748` (`Public constructors running DuplicateKeyCheck(ctx) and deleted copy constructor/assignment mandating`) — FND-330130

## Suggested fix for FND-330130

Add `std::optional<bool> dup_keys` to the private `Clone()`-only `Node(internal::NoDupCheck, ...)` constructor in `src/script/miniscript.h` (lines 614–615), initialize `has_duplicate_keys(dup_keys)`, and pass `node.has_duplicate_keys` from `Clone()` at line 582.
