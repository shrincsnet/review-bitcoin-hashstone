# Reproduction — Document the cross-scheme threshold and OP_EQUAL cost caveats in the tapscript c2 BIP

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`

## Cited source locations

- `bip-tapscript-c2.md:63-80` (`Design: scheme selected by key length; the 2-of-3 example across three schemes (L72-76)`) — FND-311013
- `bip-tapscript-c2.md:34-61` (`Motivation: P-521 not post-quantum (L39-41), SHRINCS on SHA-256 alone (L42-44), P2MR leaf keys not d`) — FND-311013
- `bip-tapscript-c2.md:188-223` (`Signature check: an empty signature returns unsatisfied and is not charged (L192-194)`) — FND-311013
- `bip-tapscript-c2.md:470-483` (`Security: stateful signing, validation time, memory, leaf version in signing`) — FND-311013
- `bip-tapscript-c2/test-vectors.json:192-198` (`Rows 190-196: c2/design and p2mr/design spends of the 2-of-3 example`) — FND-311013
- `bip-tapscript-c2.md:507-514` (`Test vector groups: c2/ includes a 2-of-3 across the three schemes`) — FND-311013
- `src/script/interpreter.cpp:368-412` (`EvalChecksigTapscript: success = !sig.empty(); only non-empty signatures are charged and verified`) — FND-311013
- `test/functional/feature_p2mr.py:84-160` (`Tree, fund, spend and sighash helpers reused by the regtest check`) — FND-311013
- `bip-tapscript-c2.md:401-404` (`Rationale: What is not kept?`) — FND-308915
- `bip-tapscript-c2.md:259-278` (`Implementation assumption, items 1-3 and the SHOULD`) — FND-308915
- `bip-tapscript-c2.md:397-399` (`Rationale: every large element is a witness item or a push`) — FND-308915
- `src/script/interpreter.cpp:466-510` (`SharedStackItem class comment, Data, constructor and operator==`) — FND-308915
- `src/script/interpreter.cpp:1010-1036` (`OP_EQUAL and OP_EQUALVERIFY`) — FND-308915
- `src/script/interpreter.cpp:574-609` (`Push size check against MaxScriptElementSize and stack.push_back(vchPushValue)`) — FND-308915
- `src/script/interpreter.cpp:2057-2065` (`Initial witness elements checked against MaxScriptElementSize and moved into SharedStackItem`) — FND-308915

## Suggested fix for FND-311013

State that a threshold across key types keeps SHRINCS's protection only if every satisfying set includes a SHRINCS key, mark the 2-of-3 as offering none, and give a form that keeps it, for example the SHRINCS key under OP_CHECKSIGVERIFY followed by a 1-of-2 of the two curve keys.

## Suggested fix for FND-308915

State that elements of equal length are read up to their first difference whether or not they are equal, so the 14 GB bound covers unequal elements too, and that sharing equal elements removes this cost only if two large elements that are not shared are then known to differ without reading them.
