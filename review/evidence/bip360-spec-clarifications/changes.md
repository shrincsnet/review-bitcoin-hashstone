# Changes and sources — Clarify BIP 360 unencumbered outputs, P2SH collision cost and 0xC2 leaf-version handling

BIP 360 defines P2MR as a native version 2 32-byte output but omits BIP 341's sentence that other lengths and P2SH-wrapped outputs stay unencumbered, and its 80-bit collision footnote. Its future-leaf rule (non-0xC0 must succeed) literally covers 0xC2, which can fail on execution, and neither BIP normatively states the activation flag gating. This PR makes those statements explicit and cross-references them between the two documents.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | Comment-only clarification that 0xc2 is a defined leaf version gated by SCRIPT_VERIFY_TAPSCRIPT_C2 and not covered by the future-leaf-version success rule. | [FND-192589](https://shrincs.review/findings/FND-192589/) |