# Recorded evidence — Reject out-of-range paths and leaf versions in the P2MR Python reference

Question: Should p2mr.py raise on negative or oversized paths and on leaf versions that are not even integers in 0..254, instead of silently mapping them to another leaf?

## FND-187219 — compute_control_block silently maps out-of-range paths to another leaf

- Severity: **low** · Reviews: 3
- Full record: [FND-187219](https://shrincs.review/findings/FND-187219/)

p2mr.py compute_control_block never validates its path argument: bits above the reached leaf depth and negative integers are masked by path & 1 and path >>= 1, returning a valid control block for a different leaf with no error and no test.

### What is happening

Neither entry nor exit validates path. Python's arithmetic >> sign-extends negatives, and bits above the reached leaf depth are never read. On the four-leaf tree [[0xc0:51,0xc0:52],[0xc0:53,0xc0:54]] (walk paths [0,2,1,3]), a clean-room model returns the in-range control block for path=4, 8, 100 and 2^64 and for path=-1, -2, -3 (each equals path mod 4); a depth-0 leaf returns control byte c1 for any path. Each result rehashes to the tree root with the leaf the bits select, so it is valid for a different leaf and fails for the intended one. No test covers this: negative_structure_tests() calls path=0 only (L453, L458), and the construction vectors carry no path input.

### Why it matters

Low severity. BIP 360 derives m from the control block length (bip-0360.mediawiki L229) and PR 7 fails another leaf's control block at the root check (interpreter.cpp L2246), so no consensus divergence exists; the defect is a silent wrong-leaf result in the reference helper.

## FND-190246 — p2mr.py silently aliases out-of-range leafVersion values instead of rejecting them

- Severity: **informational** · Reviews: 3
- Full record: [FND-190246](https://shrincs.review/findings/FND-190246/)

No: p2mr.py never checks that leafVersion is an even integer in 0..254. Odd bytes normalize consistently, but 256, negative values and True silently alias in tapleaf_hash while compute_control_block raises or emits a different byte.

### What is happening

This is not about SHRINCS itself. p2mr.py never checks that the leaf
version it is given is an even integer between 0 and 254. Values above
255, negative values, and true/false values are silently turned into a
different leaf version when the root is computed, while the control
block step then fails or disagrees.

### Why it matters

Only a little. This is example construction code, not the validator,
and odd byte values still behave consistently. But a caller mistake
can produce a root for a leaf version nobody chose, and the failure
only appears later, which is what the file says must not happen.
