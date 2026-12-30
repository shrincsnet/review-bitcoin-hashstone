# Reproduction — Add missing P2MR root-check and 0xc2 OP_IF/OP_NOTIF test vectors

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/script/interpreter.cpp:2240-2251` (`VerifyWitnessProgram, P2MR branch: the root comparison at L2246`) — FND-336873
- `test/functional/feature_p2mr.py:198-201` (`the two spends that fail at the root comparison`) — FND-336873
- `src/test/data/pq_script_assets.json` (`the p2mr rows 'control block with a Taproot internal key' and 'Merkle path of another leaf'`) — FND-336873
- `src/script/interpreter.cpp:736-760` (`EvalScript, OP_IF and OP_NOTIF: the tapscript minimal-argument check (L741-747) and the branch value`) — FND-337086
- `test/functional/feature_tapscript_c2.py:464-468` (`the rows of 'The rest of tapscript applies in leaf version 0xc2', where minimalif is run with 0x02 o`) — FND-337086
- `src/test/data/pq_script_assets.json:1597-1617` (`c2/minimalif, the only 0xc2 vector row with OP_IF, a failure`) — FND-337086
- `bip-tapscript-c2.md:125-145` (`execution follows BIP342; every other opcode keeps its definition (L132); OP_IF and OP_NOTIF still f`) — FND-337086

## Suggested fix for FND-336873

Add a vector row and a feature_p2mr.py attempt that spends the 0xc4 leaf, which needs no signature, from an output whose program is the root with its last byte changed, expecting "Witness program hash mismatch"; a second with the first byte changed. One row per byte position would catch a skipped middle byte too.

## Suggested fix for FND-337086

Four rows: OP_IF with 0x01 and with an empty argument, and OP_NOTIF with an empty argument and with
0x01; a fifth, OP_NOTIF with 0x02, also closes a case already reported. They pass on the pinned code
and catch every change tried.
