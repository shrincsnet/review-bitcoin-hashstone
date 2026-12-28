# Recorded evidence — Add 0xc2 vectors for large scripts, truncated PUSHDATA, opcode 0xff and OP_SUCCESSx ordering

Question: Should the 0xc2 vectors and functional tests cover script-size limits, truncated PUSHDATA headers, opcode 0xff and OP_SUCCESSx with a bad control block?

## FND-196745 — No bip-tapscript-c2 vector has a leaf script over 10,000 bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-196745](https://shrincs.review/findings/FND-196745/)

bip-tapscript-c2/test-vectors.json has no valid leaf script above 10,000 bytes (max 6,010, row 68). One valid row (39, c2/mix_stateless) runs 237 non-push opcodes, so that limit is exercised; an implementation copying only MAX_SCRIPT_SIZE still passes all 200 while rejecting BIP-allowed spends.

### What is happening

No valid spend has a leaf script over 10,000 bytes; the longest is 6,010 (row 68). Row 39 (c2/mix_stateless) is valid with a 286-byte script and 237 non-push opcodes, so the opcode exemption is exercised. No row exercises the script-size exemption: a verifier that keeps only MAX_SCRIPT_SIZE passes all 200 rows and rejects a valid c2 script over 10,000 bytes.

### Why it matters

A c2 leaf script is a witness item paid in block weight. A verifier copying the legacy 10,000-byte check would pass every published vector yet reject a valid spend the BIP allows, silently disagreeing with the reference.

## FND-196782 — No leaf version 0xc2 test or vector ends inside a PUSHDATA length header

- Severity: **informational** · Reviews: 3
- Full record: [FND-196782](https://shrincs.review/findings/FND-196782/)

No leaf version 0xc2 test or vector ends inside a PUSHDATA1, 2 or 4 length header expecting BAD_OPCODE. Only 0xc0 leaves in feature_taproot.py expect that error, for PUSHDATA1; pushdata*_trunc cases stop inside the payload after complete headers, and no PUSHDATA2 or 4 header is cut short.

### What is happening

This is about test coverage, not the interpreter. No functional test, unit test or vector runs a leaf version 0xc2 script that ends inside a PUSHDATA1, PUSHDATA2 or PUSHDATA4 length header. feature_taproot.py skips 0xc2 at line 1159; among its lone-byte PUSHDATA1 cases, only the 0xc0 failure leaves at lines 1167 and 1199 expect BAD_OPCODE (lines 1178 and 1211). feature_tapscript_c2.py and feature_p2mr.py contain no incomplete push header. The unit cases in script_tests.cpp, lines 1017-1027, have complete length headers and stop inside the payload. No case truncates a PUSHDATA2 or PUSHDATA4 header.

### Why it matters

An implementation of the 0xc2 rules that treats a cut-short length header as a zero-length push, or that only handles PUSHDATA1, passes every published check. Step 2.2 would not be pinned on the 0xc2 path, nor the missing-length-byte branches for PUSHDATA2 and PUSHDATA4.

## FND-199873 — No leaf version 0xc2 vector or test places opcode 0xff in a script

- Severity: **informational** · Reviews: 3
- Full record: [FND-199873](https://shrincs.review/findings/FND-199873/)

At b469e9c9 and 621d3bb8, none of the 189 leaf-0xc2 rows in test-vectors.json or 132 in pq_script_assets.json, nor feature_tapscript_c2.py, places opcode 0xff in a c2 script; the 254/255 OP_SUCCESSx boundary (executed BAD_OPCODE, unexecuted skip, pre-scan bypass) is untested.

### What is happening

In the pinned code byte 0xff is read as an opcode but is not an OP_SUCCESSx, so the pre-scan walks past it; executed, it reaches the default bad-opcode error, and in an unexecuted branch it is skipped. No published check exercises this byte: none of the 189 leaf-0xc2 rows in bip-tapscript-c2/test-vectors.json or 132 in src/test/data/pq_script_assets.json contains opcode 0xff, and feature_tapscript_c2.py uses only 0xbb and 0xd2 for its OP_SUCCESSx leaves; its 0xff bytes are witness payload or push data.

### Why it matters

An implementation that treats every byte from 187 upward as OP_SUCCESSx, or that stops its pre-scan at 0xff, passes every published check. The three outcomes differ: executed 0xff must fail; 0xff inside an unexecuted OP_IF branch must be skipped; 0xff followed by an OP_SUCCESSx must still succeed through the pre-scan.

## FND-199555 — No test pairs a 0xc2 OP_SUCCESSx leaf with an invalid control block

- Severity: **informational** · Reviews: 3
- Full record: [FND-199555](https://shrincs.review/findings/FND-199555/)

feature_tapscript_c2.py, feature_p2mr.py and both c2 vector files never pair an OP_SUCCESSx 0xc2 leaf with a failing control block. Mismatch rows use leaves without OP_SUCCESSx; the c2 OP_SUCCESSx rows succeed. The BIP and interpreter reject the commitment before the scan, an untested order.

### What is happening

No pinned test combines an OP_SUCCESSx 0xc2 leaf with an invalid control block. The functional tests always supply the valid control block, and their OP_SUCCESSx leaves all expect success; the only commitment-mismatch cases use leaves whose scripts contain no OP_SUCCESSx opcode. In both vector files the OP_SUCCESSx rows succeed, and the mismatch rows use OP_SUCCESSx-free or script-less witnesses.

### Why it matters

Yes. If the scan moved ahead of the commitment check, an uncommitted OP_SUCCESSx leaf would be accepted, and no pinned test would notice. The code is correct at this pin; this is an untested specified requirement, not a code defect.
