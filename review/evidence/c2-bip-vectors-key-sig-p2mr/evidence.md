# Recorded evidence — Fill 0xc2 BIP test-vector gaps for key sizes, empty signatures, OP_EQUAL and P2MR control blocks

Question: Should bip-tapscript-c2/test-vectors.json (and its mirrors) include vectors that fail under reversed step order, wrong key-size classification, missing P2MR structural checks, or unchecked OP_EQUAL output bytes?

## FND-187145 — bip-tapscript-c2 vectors never put a failed non-empty SHRINCS signature before OP_NOT; P-521 keys have five

- Severity: **informational** · Reviews: 3
- Full record: [FND-187145](https://shrincs.review/findings/FND-187145/)

bip-tapscript-c2.md makes a failed non-empty signature check end the script. Its test-vectors.json tests this by verdict for P-521 keys (five OP_CHECKSIG OP_NOT entries), not for SHRINCS keys: pushing false there keeps every verdict if the recorded errors are right. Core's error strings differ.

### What is happening

In bip-tapscript-c2/test-vectors.json, five invalid P-521 entries (116, 120, 122, 124, 126) spend "key OP_CHECKSIG OP_NOT" with a wrong non-empty signature; a verifier returning unsatisfied there gets them wrong. No entry does this for a SHRINCS key: entry 18, the only SHRINCS leaf with OP_NOT, has an empty signature, and all 27 invalid entries with a 48-byte key still fail if a failed SHRINCS check pushed false or added 0 (entry 193, the 2-of-3 with three non-empty signatures, only if its SHRINCS signature verifies, as its recorded error implies; not verified here). 32-byte keys have none either.

### Why it matters

An implementation could accept a SHRINCS key followed by OP_CHECKSIG OP_NOT with a wrong non-empty signature that the sigops budget covers, against the text, yet match the recorded verdicts. Only Bitcoin Core's error strings would differ; Core's vector test compares them on pq_script_assets.json, and no node test was found that loads this file.

## FND-300297 — Empty-key 0xc2 vectors use bare OP_CHECKSIG and pass under reversed step order

- Severity: **informational** · Reviews: 3
- Full record: [FND-300297](https://shrincs.review/findings/FND-300297/)

bip-tapscript-c2 Step 1 fails empty public keys before Step 2 returns unsatisfied on empty signatures. All empty-key rows in test-vectors.json (rows 30-31) use bare OP_0 OP_CHECKSIG, so an implementation reversing Steps 1 and 2 still fails row 30 and passes all 200 verdicts.

### What is happening

This finding concerns the `bip-tapscript-c2` draft test vectors and reference tests rather than SHRINCS itself. Although `src/script/interpreter.cpp`, lines 368–423, enforces Step 1 before Step 2 identically to BIP342, no vector in `bip-tapscript-c2/test-vectors.json` separates Step 1 from Step 2 by spend validity. Across all 200 entries, only rows 30 and 31 (`c2/empty_key`) pass an empty public key to a signature opcode, and both run bare `OP_0 OP_CHECKSIG` (`00ac`). Likewise, `src/test/tapscript_c2_tests.cpp`, lines 214–218, tests an empty key only with a non-empty signature.

### Why it matters

An implementation reversing Steps 1 and 2 returns *unsatisfied* (pushing empty) when both `pk` and `sig` are empty. On `OP_0 OP_CHECKSIG`, it still rejects row 30 at final stack evaluation and passes all 200 pass/fail verdicts, yet accepts consensus-invalid spends such as `OP_0 OP_CHECKSIG OP_NOT` or `OP_1 OP_0 OP_CHECKSIGADD`.

## FND-302702 — Non-empty keys of 1 to 31 bytes lack a 0xc2 unknown-key test and can be misclassified

- Severity: **informational** · Reviews: 2
- Full record: [FND-302702](https://shrincs.review/findings/FND-302702/)

The interpreter treats key sizes 1, 31, 520, 521 and 6000 as unknown in a 0xc2 leaf, charging 50, skipping verification and returning the discourage error. No deterministic key-size test covers 1-31; changing ==32 to <=32 passes all existing key-size tests and misclassifies them as secp256k1.

### What is happening

This concerns the Bitcoin Core tests, not the scheme itself. No deterministic test uses a non-empty key of 1 to 31 bytes in leaf version 0xc2. Changing the exact 32-byte arm at the interpreter line 400 to a bound of 32 bytes or less passes every existing key-size test: size 0 still hits the empty-key error at line 398, size 32 still checks Schnorr, and larger unknown sizes are unchanged. Sizes 1 to 31 would instead be treated as secp256k1, calling the Schnorr checker and skipping the discouragement check at lines 418-419.

### Why it matters

Only implementation conformance is affected; the specification requires every other non-zero size to be charged 50 and treated as unknown. With the wrong bound, sizes 1 to 31 would be signature-checked and evade the discourage error. The pinned interpreter itself is correct.

## FND-189181 — 0xc2 script vectors miss 32-byte empty-sig CHECKSIGVERIFY and 32/48-byte tight-budget checks

- Severity: **informational** · Reviews: 3
- Full record: [FND-189181](https://shrincs.review/findings/FND-189181/)

Answer to LEAD-auto-GRV-119869-2: in bip-tapscript-c2/test-vectors.json (200) and PR 6 pq_script_assets.json (168), 32-byte keys lack an empty-sig OP_CHECKSIGVERIFY vector, and 32- and 48-byte keys lack a tight-budget empty-sig vector failing if weight 50 or 160 is charged.

### What is happening

Both vector files omit two empty-signature checks. First, neither file contains a 0xc2 spend that passes an empty signature to `OP_CHECKSIGVERIFY` with a 32-byte key (only 48-byte and 66-byte keys have such a failure vector). Second, neither file contains a 0xc2 spend whose remaining validation-weight budget before an empty-signature check is below 50 for a 32-byte key or below 160 for a 48-byte stateful SHRINCS key (only 66-byte keys have an exact zero-margin vector).

### Why it matters

The reference node implementation at commit `b469e9c9` handles empty signatures properly, so no consensus defect in that node is claimed. However, an independent verifier that skips `OP_CHECKSIGVERIFY` failure on an empty 32-byte signature or wrongly charges 50 or 160 validation weight on an empty signature passes every vector in both files.

## FND-193974 — c2 P2MR vectors never reject a 0xc2 control byte, a bad control size, or test depth 128

- Severity: **informational** · Reviews: 3
- Full record: [FND-193974](https://shrincs.review/findings/FND-193974/)

All 16 p2mr/ rows in the leaf version 0xc2 vectors use control byte 0xc3 at depths 0-2. No row in the 200 expects a P2MR control-bit or control-size rejection, and none spends a 0xc2 leaf at depth 128, so those BIP 360 structural rules are untested for 0xc2 in this file.

### What is happening

This is about those test vectors, not SHRINCS itself. All 16 P2MR rows use control byte 0xc3 at depths 0 to 2. No row expects a control-bit or control-size rejection, and none spends a 0xc2 leaf at depth 128. An implementation skipping the structural checks for 0xc2, or capping its path at depth 2, passes every row.

### Why it matters

Informational: the reference code enforces both rules, but a reader validating only against this file would never test them on a 0xc2 leaf. Clearing bit 0 of a valid row leaves its Merkle root unchanged, so only the missing check separates that spend from acceptance.

## FND-308666 — The 0xc2 vectors never check the bytes that OP_EQUAL pushes

- Severity: **informational** · Reviews: 3
- Full record: [FND-308666](https://shrincs.review/findings/FND-308666/)

All 18 scripts containing OP_EQUAL in bip-tapscript-c2/test-vectors.json end with it. A one-byte zero in place of empty, or 02 in place of 01, preserves their final truth values. A second comparison distinguishes each result.

### What is happening

This concerns the Hashstone script vectors, outside SHRINCS itself. All 18 scripts containing OP_EQUAL end with it. None checks that the result is empty for unequal inputs or exactly 01 for equal inputs.

### Why it matters

An interpreter could push one byte 00 for false and 02 for true and still match every recorded outcome. A later OP_EQUAL comparing the result with an empty element or 01 would detect either difference.

## FND-308297 — Five unknown-key vector comments omit the non-empty signature condition

- Severity: **informational** · Reviews: 2
- Full record: [FND-308297](https://shrincs.review/findings/FND-308297/)

Five comments describe unknown keys as accepting every signature. The empty-signature examples reuse the same 49-byte and 67-byte keys and append OP_NOT because OP_CHECKSIG returns false. The expected spend results are correct.

### What is happening

This concerns Hashstone's 0xc2 test vectors. Four comments in test-vectors.json and one in pq_script_assets.json say that every signature passes for an unknown key. The same files call the empty vector a signature and show that it returns false.

### Why it matters

Both examples for the same key appear under `success`. A reader can mistake a successful spend for a satisfied signature check. In the empty case, the script succeeds because OP_NOT reverses the result.
