# Verification & Combined Compatibility — `bitcoin-hashstone/bitcoin`

Pinned commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/waystone-helper-bytes-check` | 1 | +1/-0 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p521_tests,large_stack_item_tests,pq_script_assets_tests,script_standard_tests` | PASS |
| `proposal/pin-keypair-output-aliasing-tests` | 2 | +48/-4 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p521_tests,large_stack_item_tests,pq_script_assets_tests,script_standard_tests` | PASS |

## 3-Way Combined Merge Check

- Status: **CLEAN**
- Detail: All 2 proposal branches combined cleanly onto pinned main (3 total files touched).
- Combined changed files (3): `src/secp521r1/p521/src/modules/extrakeys/main_impl.h`, `src/test/p521_tests.cpp`, `test/functional/test_framework/script.py`
