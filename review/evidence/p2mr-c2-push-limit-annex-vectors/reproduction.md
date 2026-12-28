# Reproduction — Add P2MR leaf 0xc2 push-limit and annex vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/test/data/pq_script_assets.json:2952-3014` (`p2mr/secp and p2mr/future annex entries 94-96 (leaf 0xc0, 0xc4)`) — FND-187298
- `src/test/data/pq_script_assets.json:3080-3317` (`p2mr leaf-0xc2 entries 100-110 (no annex)`) — FND-187298
- `src/test/data/pq_script_assets.json:6477-6496` (`entry 119 p2mr/short two elements, the last an annex`) — FND-187298
- `src/test/data/pq_script_assets.json:7343-7449` (`p521/tapscript entries 161-165 (P2TR leaf 0xc2 annex rows 161-164; 165 absent annex)`) — FND-187298
- `src/test/pq_script_assets_tests.cpp:75-122` (`pq_script_assets loop over all entries`) — FND-187298
- `src/script/interpreter.cpp:2056-2060` (`ExecuteWitnessScript initial-stack element-size check`) — FND-187298
- `src/script/interpreter.cpp:2131-2148` (`ExecuteTapleaf leaf-version dispatch and validation weight`) — FND-187298
- `src/script/interpreter.cpp:2189-2252` (`VerifyWitnessProgram P2TR/P2MR annex branches and dispatch`) — FND-187298
- `src/script/script.h:61-64` (`ANNEX_TAG and >=2-element annex comment`) — FND-187298
- `src/script/script.h:33-34` (`MAX_SCRIPT_ELEMENT_SIZE = 520`) — FND-187298
- `src/script/script.h:85-88` (`MAX_TAPSCRIPT_C2_ELEMENT_SIZE = 6000`) — FND-187298
- `src/script/interpreter.h:218-222` (`MaxScriptElementSize`) — FND-187298
- `test/functional/feature_p2mr.py:203-209` (`P2MR annex attempts on secp (0xc0) and future (0xc4)`) — FND-187298
- `test/functional/feature_p2mr.py:244-249` (`P2MR short-witness cases including two-element 0x50`) — FND-187298
- `test/functional/feature_p2mr.py:304-317` (`P2MR leaf-0xc2 SHRINCS and c2_drop entries 100-105 without annex`) — FND-187298
- `test/functional/feature_p2mr.py:336-369` (`P2MR leaf-0xc2 P-521 entries 106-110 without annex`) — FND-187298
- `test/functional/feature_p521_tapscript.py:63` (`ANNEX constant 41 bytes`) — FND-187298
- `test/functional/feature_p521_tapscript.py:304-315` (`P-521 leaf-0xc2 annex cases emitting entries 161-165 (161-164 annex, 165 absent annex)`) — FND-187298
- `bip-0360.mediawiki:224-239` (`P2MR annex rule and initial stack excluding annex`) — FND-187298
- `bip-tapscript-c2.md:95-103` (`0xc2 applies to Taproot script path and P2MR; initial stack excludes annex`) — FND-187298
- `bip-tapscript-c2.md:507-518` (`vector group descriptions: annexes only in the p521/ group`) — FND-187298
- `src/test/data/pq_script_assets.json:1448-1487` (`c2/ push boundary rows: index 68, 6,000-byte push accepted (comment line 1448); index 69, 6,001-byte`) — FND-187440
- `src/test/data/pq_script_assets.json:256-276` (`c2/ signature rows: index 12, 5,777-byte stateless signature accepted (comment line 256); index 13, `) — FND-187440
- `src/test/data/pq_script_assets.json:3106-3194` (`p2mr/ element boundary rows, the group's only limit-sized rows: index 101, 5,777-byte stateless sign`) — FND-187440
- `src/test/pq_script_assets_tests.cpp:79-121` (`replay of the JSON rows only: own flags, required-deployment subset for failures, flag subsets/super`) — FND-187440
- `bip-tapscript-c2/test-vectors.json:70-93` (`c2/ push rows at lines 70-72 (indices 68-70) beside p2mr/ element rows at lines 92-93 (indices 90/91`) — FND-187440
- `bip-tapscript-c2/test-vectors.json:14-15` (`the only 5,778-byte element of either corpus: index 13, c2/ row, stateless signature with explicit h`) — FND-187440
- `bip-tapscript-c2/test-vectors.json:152-153` (`unexecuted-branch push rows: index 150, 6,001-byte push rejected (line 152); index 151, 6,000-byte p`) — FND-187440
- `bip-tapscript-c2.md:26-32` (`stack elements up to 6,000 bytes in 0xc2 leaf versions, sized for SHRINCS signatures of 548 to 5,777`) — FND-187440
- `bip-tapscript-c2.md:96-100` (`the same leaf-version rules when an output is spent via a P2MR spend as defined in BIP360`) — FND-187440
- `bip-tapscript-c2.md:129-129` (`push opcodes: BIP342 fails beyond 520 bytes, leaf version 0xc2 fails beyond 6,000 bytes`) — FND-187440
- `bip-tapscript-c2.md:331-334` (`why 6,000: the largest SHRINCS signature is 5,777 bytes, 5,778 with its hash_type`) — FND-187440
- `bip-tapscript-c2.md:461-464` (`default standardness for 0xc2 witness stack elements: 5,778 bytes, the size of a stateless signature`) — FND-187440
- `bip-tapscript-c2.md:518-518` (`the p2mr/ vector group: leaves of version 0xc2 in P2MR outputs`) — FND-187440
- `src/test/data/pq_script_assets.json:3080-3317` (`rows 100-110: every P2MR row with leaf version 0xc2 (c2_drop at 3166-3208)`) — FND-279515
- `src/test/data/pq_script_assets.json:1441-1498` (`rows 68-70: Taproot push_max, push_over, push4`) — FND-279515
- `test/functional/feature_p2mr.py:294-369` (`shrincs_keys, p521_keys: every 0xc2 leaf of the P2MR test`) — FND-279515
- `test/functional/feature_tapscript_c2.py:300-327` (`push_max, push_over, push4 leaves and the Taproot output that holds them`) — FND-279515
- `src/script/interpreter.cpp:570-575` (`EvalScriptImpl: size check on each push read from the script`) — FND-279515
- `src/script/interpreter.cpp:2056-2060` (`ExecuteWitnessScript: size check on each initial witness element`) — FND-279515
- `src/script/interpreter.h:221-222` (`MaxScriptElementSize`) — FND-279515
- `contrib/hashstone-vectors/results/2026-12-21.json:563-584` (`a second implementation words the witness-element error and the push error differently`) — FND-279515

## Suggested fix for FND-187298

Add vectors for a P2MR 0xc2 spend with a 0x50 annex (valid, and one omitting it); a one-item witness starting 0x50; a consensus-valid annex over 520 bytes (and over 6,000 for leaf version 0xc2); and a Taproot key-path spend whose signature starts with 0x50 or carries an annex.

## Suggested fix for FND-187440

Per file, two rows mirroring the `p2mr/c2_drop` pair: a 6,000-byte push from a P2MR 0xc2 leaf that succeeds, a 6,001-byte push that fails. One row pairing the stateless signature with an explicit *hash_type* byte, a 5,778-byte element, closes that side.

## Suggested fix for FND-279515

Add three P2MR rows that reuse the Taproot scripts: a 6,000-byte push by OP_PUSHDATA2 and one by OP_PUSHDATA4, both valid, and a 6,001-byte push that fails with "Push value size limit exceeded". test/functional/feature_p2mr.py generates the P2MR rows, so the leaves belong there.
