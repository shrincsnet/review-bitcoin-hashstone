# Reproduction — Reject out-of-range paths and leaf versions in the P2MR Python reference

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `bip-0360/ref-impl/python/p2mr_validation.py`
- `bip-0360/ref-impl/python/test_p2mr_validation.py`

## Cited source locations

- `bip-0360/ref-impl/python/p2mr.py:122-153` (`compute_control_block`) — FND-187219
- `bip-0360.mediawiki:229` (`control block length 1 + 32 * m`) — FND-187219
- `src/script/interpreter.cpp:2108-2115` (`ComputeP2MRMerkleRoot`) — FND-187219
- `src/script/interpreter.cpp:2222-2251` (`VerifyWitnessProgram P2MR script-path branch`) — FND-187219
- `bip-0360/ref-impl/python/p2mr.py:61-64` (`get_compact_size validates isinstance and range, unlike leafVersion paths`) — FND-190246
- `bip-0360/ref-impl/python/p2mr.py:83-101` (`tapleaf_hash masks tapleaf_ver & 0xfe unchecked; compute_merkle_root passes leafVersion`) — FND-190246
- `bip-0360/ref-impl/python/p2mr.py:132-153` (`compute_control_block bytes([leafVersion | 1]) unchecked`) — FND-190246
- `bip-0360/ref-impl/python/p2mr.py:435-440` (`malformed trees must raise, never silently return a wrong root`) — FND-190246
- `bip-0360.mediawiki:153` (`leaf version is seven high bits of control byte, last bit must be 1`) — FND-190246
- `src/script/interpreter.cpp:2070-2073` (`ComputeTapleafHash takes uint8_t leaf version`) — FND-190246
- `src/script/interpreter.cpp:2244-2245` (`control low bit rejected, leaf version masked`) — FND-190246

## Suggested fix for FND-187219

Reject path < 0 and a nonzero residual path with ValueError, and add negative tests for path=-1 and path=2^depth.

## Suggested fix for FND-190246

Check the leaf version once, where it is read: require an integer that
is not true/false, even, and between 0 and 254, and raise otherwise.
Add error cases for 256, a negative value, and true to the negative
structure tests.
