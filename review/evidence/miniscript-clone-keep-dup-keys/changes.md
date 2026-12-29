# Changes and sources — Preserve has_duplicate_keys when cloning miniscript nodes

Clone() uses the private NoDupCheck constructor, which leaves has_duplicate_keys unset. CheckDuplicateKey() and IsSane() then return false on every clone. Pass the original value through the constructor.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/miniscript.h` | The private clone-only constructor now accepts the cached duplicate-key result and Clone() passes it along, so clones keep their sanity result. | [FND-330130](https://shrincs.review/findings/FND-330130/) |
| `src/test/miniscript_tests.cpp` | Adds a test that a sane expression stays sane after Clone() and that one with a repeated key stays insane. | [FND-330130](https://shrincs.review/findings/FND-330130/) |