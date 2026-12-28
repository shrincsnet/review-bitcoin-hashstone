# Reproduction — Add missing BIP 360 spending vectors (annex, codeseparator, hash types, control block, node-only rows)

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `bip-0360.mediawiki:224-227` — FND-198183
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:140-154` — FND-198183
- `bip-tapscript-c2/test-vectors.json:138-141` — FND-198183
- `src/test/data/pq_script_assets.json:2942-3010` — FND-198183
- `src/test/data/pq_script_assets.json:6478-6492` — FND-198183
- `src/test/data/pq_script_assets.json:7344-7424` — FND-198183
- `src/script/interpreter.cpp:2193-2233` — FND-198183
- `bip-0360/ref-impl/python/p2mr.py:65-77` — FND-198183
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1-1612` (`p2mr_spending.json: 3 scriptPathSpending groups and 11 invalidSpending rows`) — FND-187588
- `bip-0360.mediawiki:247-249` (`Common Signature Message Construction = BIP 342`) — FND-187588
- `src/script/interpreter.cpp:1676-1685` (`SignatureHashSchnorr: tapleaf_hash, key_version, m_codeseparator_pos`) — FND-187588
- `src/script/interpreter.cpp:558-562` (`m_codeseparator_pos initial value 0xffffffff`) — FND-187588
- `src/script/interpreter.cpp:1163-1169` (`OP_CODESEPARATOR sets m_codeseparator_pos to opcode_pos`) — FND-187588
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1583-1596` (`p2mr_spend_undefined_hash_type`) — FND-189817
- `bip-0360.mediawiki:247-250` (`Common Signature Message Construction`) — FND-189817
- `src/script/interpreter.cpp:1631-1635` (`SignatureHashSchnorr hash_type check`) — FND-189817
- `src/script/interpreter.cpp:1869-1879` (`CheckSchnorrSignature`) — FND-189817
- `test/functional/test_framework/script.py:818-834` (`TaprootSignatureMsg`) — FND-189817
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json:1-1612` — FND-196114
- `bip-0360.mediawiki:219-253` — FND-196114
- `bip-tapscript-c2/test-vectors.json:1-202` — FND-196114
- `src/test/data/pq_script_assets.json:2794-6542` — FND-196114
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json` (`invalidSpending (11 cases) and scriptPathSpending (11 inputs): control block sizes 1, 33, 65, 4097`) — FND-197786
- `bip-0360.mediawiki:229-238` (`Script Validation: control block length 1 + 32 * m, Merkle path from every 32 bytes after the contro`) — FND-197786
- `test/functional/feature_p2mr.py:194-217` (`invalid control block cases (depth-1 leaf, internal key inserted); one-leaf tree cases use only the `) — FND-197786

## Suggested fix for FND-198183

Add annexes of 253 bytes or more, including one signed spend covering the annex that expects success and one signed as if no annex were present that expects failure. Include 253 bytes and a length above 256 so both length bytes are nonzero.

## Suggested fix for FND-187588

Add one scriptPathSpending input whose leaf script is
OP_CODESEPARATOR <pk> OP_CHECKSIG, signed with codeseparator position 0 (or the
opcode's position), plus a matching failure row signed as if no
OP_CODESEPARATOR executed.

## Suggested fix for FND-189817

Add invalidSpending rows for a 65-byte signature ending in 0x00 and an undefined hash type with low two bits 1, 2, or 3 (such as 0x85 or 0x05), where both message rules match.

## Suggested fix for FND-196114

Add the missing P2MR rows to the BIP 360 spending file, or include the node asset rows by reference, so each of the 11 behaviors and the 0xc2 relay row has a pinned vector.

## Suggested fix for FND-197786

Add an invalid case: a one-leaf output spent with the control byte followed by 32 arbitrary bytes, expected to fail with a witness program mismatch. Mirror it in the functional test next to the 65-byte case.
