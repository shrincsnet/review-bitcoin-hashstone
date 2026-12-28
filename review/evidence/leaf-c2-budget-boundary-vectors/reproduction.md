# Reproduction — Add budget-boundary vectors for leaf 0xc2 charges

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `test/functional/feature_tapscript_c2.py`

## Cited source locations

- `src/test/data/pq_script_assets.json` (`all 168 entries; nine end a leaf 0xc2 budget at exactly 0 or -1`) — FND-190045
- `src/script/interpreter.cpp:378-397` (`EvalChecksigTapscript: charge selection and the below-zero test`) — FND-190045
- `src/script/interpreter.cpp:2133-2148` (`ExecuteTapleaf: leaf version dispatch and start of the budget (L2145)`) — FND-190045
- `src/test/fuzz/script_interpreter.cpp:19-72` (`FUZZ_TARGET(script_interpreter), FUZZ_TARGET(sighash_cache)`) — FND-190045
- `src/test/fuzz/script_flags.cpp:27-82` (`FUZZ_TARGET(script_flags): assertions at L63, L75 and L77`) — FND-190045
- `src/test/pq_script_assets_tests.cpp:69-122` (`pq_script_assets test case`) — FND-190045
- `test/functional/feature_tapscript_c2.py:400-423` (`validation weight cases; see also L248-261, L361 and L381`) — FND-190045
- `test/functional/feature_p521_tapscript.py:292-309` (`budget cases for 66-byte keys`) — FND-190045
- `test/functional/feature_p2mr.py:327-369` (`P-521 keys in P2MR leaves`) — FND-190045
- `src/script/script.h:66-91` (`validation weight constants`) — FND-190045
- `src/script/interpreter.h:243-332` (`m_validation_weight_left (L243-246), BaseSignatureChecker (L296-332)`) — FND-190045

## Suggested fix for FND-190045

For each uncovered rule, add one spend that ends with a budget of exactly 0 and one that ends at -1. For empty signatures, one valid spend at 0 is enough. A fuzz target that builds such spends and checks them with simple arithmetic would cover all rules together.
