# Reproduction — Document sorted TapBranch hashing in BIP 360 Merkle listing

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `bip-0360/merkle-tapbranch-ordering.md`

## Cited source locations

- `bip-0360.mediawiki:127-138` (`Design: script tree Merkle root listing`) — FND-327766
- `bip-0360.mediawiki:223-238` (`Script Validation: sorted TapBranch fold and root comparison`) — FND-327766
- `bip-0360/ref-impl/python/p2mr.py:91-119` (`tapbranch_hash, compute_merkle_root`) — FND-327766
- `bip-0360/ref-impl/common/tests/data/p2mr_construction.json` (`test_vectors, including p2mr_simple_lightning_contract`) — FND-327766
- `bip-0360/ref-impl/common/tests/data/p2mr_pqc_construction.json` (`test_vectors`) — FND-327766
- `bip-0360/ref-impl/common/tests/data/p2mr_spending.json` (`scriptPathSpending`) — FND-327766
- `src/script/interpreter.cpp:2075-2115` (`ComputeTapbranchHash, ComputeMerkleRootFromPath, ComputeP2MRMerkleRoot`) — FND-327766
- `src/script/interpreter.cpp:2238-2248` (`VerifyWitnessProgram: P2MR commitment check`) — FND-327766
- `src/test/data/pq_script_assets.json` (`rows with the P2MR flag and a success witness`) — FND-327766

## Suggested fix for FND-327766

Add a sentence to the listing saying that the two hashes in each TapBranch are sorted, smaller first, before hashing,
and point to lines 234-236. Swapping the operands at line 136 alone would not
help, because the right order depends on the hash values.
