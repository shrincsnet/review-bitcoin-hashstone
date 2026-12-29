# Reproduction — Document and assert an even leaf_version in ComputeTapleafHash

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/script/interpreter.cpp`
- `src/script/interpreter.h`

## Cited source locations

- `src/script/interpreter.h:258-260` (`TAPROOT_LEAF_MASK, TAPROOT_LEAF_TAPSCRIPT & TAPROOT_LEAF_TAPSCRIPT_C2 constants`) — FND-330327
- `src/script/interpreter.h:416-426` (`ComputeTapleafHash declaration vs neighbouring Merkle helpers with precondition notes`) — FND-330327
- `src/script/interpreter.cpp:2070-2120` (`ComputeTapleafHash (no assert/mask) vs sibling Merkle helpers`) — FND-330327
- `src/script/interpreter.cpp:2210-2252` (`VerifyWitnessProgram Taproot (L2215) and P2MR (L2243-2246) callers masking control[0] & TAPROOT_LEAF`) — FND-330327
- `src/script/signingprovider.cpp:429-440` (`TaprootBuilder::Add even-version assert before ComputeTapleafHash`) — FND-330327
- `src/script/signingprovider.cpp:521-535` (`TaprootBuilder::Build odd-version skip and control[0] & TAPROOT_LEAF_MASK match`) — FND-330327
- `src/script/sign.cpp:550-561` (`SignTaprootScript TAPROOT_LEAF_TAPSCRIPT check before ComputeTapleafHash`) — FND-330327
- `src/test/script_tests.cpp:1722-1730` (`compute_tapleaf unit test for 0xc0 and 0xc2`) — FND-330327
- `src/test/large_stack_item_tests.cpp:58-68` (`P2MR 0xc2 Spend helper constructing control=0xc3 and passing TAPROOT_LEAF_TAPSCRIPT_C2 to ComputeTap`) — FND-330327
- `bip-0360.mediawiki:229-232` (`BIP 360 leaf version v = c[0] & 0xfe and mandatory bit 0 = 1 in P2MR control[0]`) — FND-330327

## Suggested fix for FND-330327

Document in src/script/interpreter.h that leaf_version must be even and add assert((leaf_version & ~TAPROOT_LEAF_MASK) == 0) in ComputeTapleafHash, matching TaprootBuilder::Add.
