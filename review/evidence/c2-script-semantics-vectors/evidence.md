# Recorded evidence — Add 0xc2 vectors for OP_SUCCESSx stack limits, PICK/ROLL, large-item hashing and unexecuted multisig

Question: Should the 0xc2 vectors and functional tests cover OP_SUCCESSx with an oversized initial stack, OP_PICK/OP_ROLL on large items, all five hash opcodes on 521+ byte items, and OP_CHECKMULTISIG in an unexecuted branch?

## FND-192875 — No leaf 0xc2 vector or test lets an OP_SUCCESSx override the 1,000-element initial stack limit

- Severity: **informational** · Reviews: 3
- Full record: [FND-192875](https://shrincs.review/findings/FND-192875/)

bip-tapscript-c2 step 2.1 makes an OP_SUCCESSx win before step 3's 1,000-element limit. Both vector files and feature_tapscript_c2.py test 1,001 elements only without OP_SUCCESSx; their OP_SUCCESSx spends start with at most 1 element. Leaf 0xc0 tests the pair.

### What is happening

This concerns the 0xc2 vectors and tests, not SHRINCS. The order is tested from one side only. A 0xc2 spend with 1,001 elements and no OP_SUCCESSx is refused, in both vector files and in the functional test. No 0xc2 spend pairs an OP_SUCCESSx with more than 1,000 elements: the two 0xc2 spends with an OP_SUCCESSx start with 0 or 1 element. The node's tests have that pair for leaf version 0xc0 only, and it is not in the vector files.

### Why it matters

Slightly. Bitcoin Core is correct, by reading, and it runs the same lines for 0xc0, where the order is tested. But an implementation that counts the elements before looking for OP_SUCCESSx in 0xc2 would pass every 0xc2 vector, and would refuse spends that the draft makes valid. A model (second script) agrees: counting first changes no published 0xc2 result; checking size first fails c2/success_wins.

## FND-193026 — No fixed 0xc2 test checks OP_PICK/OP_ROLL at n=0 or deepest depth on a large item

- Severity: **informational** · Reviews: 3
- Full record: [FND-193026](https://shrincs.review/findings/FND-193026/)

BIP lines 127-142, 250 and 261-274 allow 6,000-byte items and 1,000-item stacks and recommend shared truth values and hashes. Fixed 0xc2 tests use only n=1 on 600 bytes and drop the selected item; random tests draw n=0..7 and cannot show the memo survived.

### What is happening

No fixed test checks that the selected item keeps that memo. The functional test uses a 600-byte item at index 1 and drops the selected item; both pinned vector corpora repeat those two cases. None uses index 0, the deepest valid index 998, a 6,000-byte item, or a hash or truth test on the moved item. The randomized test draws indices 0 to 7 and compares final hashes but cannot reach 998 or distinguish a surviving memo from a rebuilt one.

### Why it matters

A later change that copied the selected item without its memo, or mishandled the erase at the deepest slot, could pass every fixed test. Only a random run that kept the moved item and succeeded would catch it.

## FND-193103 — Functional tests send 521+ byte items through OP_SHA256 only, not the other four hash opcodes

- Severity: **informational** · Reviews: 3
- Full record: [FND-193103](https://shrincs.review/findings/FND-193103/)

No functional test sends a 521-byte or larger item through OP_RIPEMD160, OP_SHA1, OP_HASH160, or OP_HASH256; feature_tapscript_c2.py exercises only OP_SHA256 on a 600-byte item. All five are covered only by the unit test large_stack_item_tests.

### What is happening

This is about the Bitcoin Hashstone functional test suite, not the SHRINCS scheme. test/functional/feature_tapscript_c2.py, lines 282 and 442-449, sends a 600-byte element through OP_SHA256 only. No pinned test under test/functional builds a spend that sends a 521-byte or larger element through OP_RIPEMD160, OP_SHA1, OP_HASH160, or OP_HASH256. Large-element hash coverage for all five opcodes is only in the unit test large_stack_item_tests, lines 122-139.

### Why it matters

A regression that handled one of the four other hash opcodes differently on an element larger than 520 bytes, or failed to use the shared element, would pass every functional test. The unit test still compares the two execution paths, so no defect in the pinned node code and no consensus consequence is claimed.

## FND-193649 — 0xc2 vectors and tests never put OP_CHECKMULTISIG in an unexecuted branch

- Severity: **informational** · Reviews: 3
- Full record: [FND-193649](https://shrincs.review/findings/FND-193649/)

bip-tapscript-c2.md keeps BIP342's rule that OP_CHECKMULTISIG and OP_CHECKMULTISIGVERIFY fail only when executed and are ignored in an unexecuted branch. Every 0xc2 vector and test with a fixed expected result runs the opcode. An implementation that rejects them in a false branch passes all of them.

### What is happening

Only the executed half is tested. Both vector files have one multisig leaf, 000000ae, which runs the opcode and fails, and the functional test does the same. No 0xc2 vector or test with a fixed expected result puts either opcode in a false branch.

### Why it matters

An implementation that rejects both opcodes wherever they appear, like the old disabled opcodes, keeps every stored verdict, yet rejects valid spends such as OP_0 OP_IF OP_CHECKMULTISIG OP_ENDIF OP_1, a consensus split. Done through the shared tapscript check, it hits leaf 0xc0 too. Bitcoin Core is correct; the risk is for implementations checked against these vectors.
