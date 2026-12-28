# Recorded evidence — Add 0xc2 leaf vectors for large pushes, OP_SUCCESSx, OP_VERIF and 0xc2 stack-element comparisons

Question: Should the 0xc2 interpreter edge cases (large pushes before OP_SUCCESSx, unexecuted OP_VERIF/OP_VERNOTIF, large element comparison) be pinned in the shared vector file and functional test?

## FND-188581 — 0xc2 vectors omit large inline pushes followed by OP_SUCCESSx

- Severity: **informational** · Reviews: 3
- Full record: [FND-188581](https://shrincs.review/findings/FND-188581/)

All 168 shared assets and 200 draft vectors lack a script combining an inline >520-byte push with OP_SUCCESSx, although the 0xc2 interpreter accepts 521-6,000-byte OP_PUSHDATA2/4 payloads before OP_SUCCESSx. The exact pre-scan boundary is untested.

### What is happening

This finding concerns the Hashstone Bitcoin implementation's test vectors, not SHRINCS itself. The 168 shared-asset entries and 200 draft entries contain no leaf script with both an inline push above 520 bytes and `OP_SUCCESSx`. Large pushes and `OP_SUCCESSx` appear only in separate cases, so this exact decoding path is absent.

### Why it matters

The implementation accepts every valid `OP_PUSHDATA2` or `OP_PUSHDATA4` payload from 521 through 6,000 bytes before `OP_SUCCESSx`. An implementation that wrongly returned `SCRIPT_ERR_PUSH_SIZE` only for that combined case would pass these vectors while diverging from the draft and the reference code.

## FND-199661 — No test covers an oversized push in an unexecuted branch before a success opcode in the new leaf version

- Severity: **informational** · Reviews: 3
- Full record: [FND-199661](https://shrincs.review/findings/FND-199661/)

At the pinned hashstone commit, no functional or script test exercises a well-formed >6,000-byte OP_PUSHDATA2 inside an unexecuted OP_IF branch followed by OP_SUCCESSx in a 0xc2 leaf, and no test anywhere uses the DISCOURAGE_OP_SUCCESS flag.

### What is happening

This is not about the specification text itself; it is about the implementation's test suite. No test builds the one script shape the scan treats specially: a well-formed push of more than 6,000 bytes, written with the two-byte length form, inside a branch that is not taken, with a success opcode after it, in a leaf of the new version. The same spend under the policy flag that discourages success opcodes is likewise untested.

### Why it matters

The behaviour was traced before and follows the design, so nothing here shows the code is wrong. What is missing is a guard. An edit that made the scan weigh pushes, or respect untaken branches, would change what such a script does, and no test would notice the change.

## FND-190688 — 0xc2 tests omit OP_VERIF and OP_VERNOTIF in unexecuted branches

- Severity: **informational** · Reviews: 3
- Full record: [FND-190688](https://shrincs.review/findings/FND-190688/)

feature_tapscript_c2.py and both vector files contain no OP_VERIF or OP_VERNOTIF opcode in a 0xc2 leaf. EvalScriptImpl rejects both with BAD_OPCODE even when unexecuted, identically for SharedStackItem and valtype, but a regression skipping them there would pass every stored test.

### What is happening

This is about the node's tests, not SHRINCS itself. The shared template used for 0xc2 stack items handles both opcodes exactly like the ordinary byte-vector interpreter: both reach the switch, both hit the default error, and no item operation depends on the stack type. However, the 0xc2 functional test and the stored test vector files contain no OP_VERIF or OP_VERNOTIF in a 0xc2 script, so this path is not exercised on either stack type.

### Why it matters

Consensus behavior is correct today. A change that ignored both opcodes in unexecuted 0xc2 branches, or special-cased only the shared-pointer stack, would pass every stored test while changing the validity of malformed conditional scripts.

## FND-190063 — pq_script_assets.json and feature_tapscript_c2.py compare no two separate large elements; the BIP's vectors do

- Severity: **informational** · Reviews: 3
- Full record: [FND-190063](https://shrincs.review/findings/FND-190063/)

SharedStackItem equality is correct: O(1) for unequal sizes, a full scan for a last-byte difference. But no entry in PR 7's pq_script_assets.json and no leaf in feature_tapscript_c2.py compares two separate elements above 520 bytes; in my model, five wrong versions match every JSON entry.

### What is happening

This concerns the Bitcoin Core pull request for leaf version 0xc2, not SHRINCS itself. The pull request adds an equality function for stack items (interpreter.cpp, lines 507-510). It first checks whether the two items share storage, and only then compares sizes and bytes. None of the 168 entries in pq_script_assets.json, and no leaf in feature_tapscript_c2.py, compares two separate elements above 520 bytes. Their only comparison of large elements is `OP_DUP OP_EQUAL`, which stops at the shared storage check.

### Why it matters

The function is correct today. But a later change that broke the byte comparison for large elements would pass every fixed entry in those two files. The randomised test in large_stack_item_tests.cpp could notice, but only by chance: in my simulation it missed one such error in 35% to 54% of runs. A wrong result here would make nodes disagree about whether a spend is valid.
