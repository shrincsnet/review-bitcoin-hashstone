# BIP 360: ordering of TapBranch children

When the script tree Merkle root is computed, each TapBranch hashes its two
child hashes **after sorting them lexicographically, smaller first**. The
children are not joined in the order in which they are drawn or listed.

This is the same rule as in BIP 341. The order depends on the hash values
themselves, so it cannot be read off the shape of the tree. For example, a
leaf `E` is hashed before a branch `CD` only when `E` is smaller than `CD`.

Implementations that fold a tree in written order (left child first, then
right child) get a different root for most multi-leaf trees and will fail to
match the output commitment.

The normative description is in the Script Validation section of
`bip-0360.mediawiki`, where the Merkle path is folded with a sorted TapBranch
hash. The same rule is implemented in the reference implementation
(`bip-0360/ref-impl/python/p2mr.py`) and in the consensus code
(`ComputeTapbranchHash` in `src/script/interpreter.cpp`).

When reading the five-leaf example in the Design section, apply this sorting
at every TapBranch.
