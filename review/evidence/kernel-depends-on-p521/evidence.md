# Recorded evidence — Make bitcoinkernel depend on bitcoin_p521 in CMake

Question: Should bitcoinkernel declare an explicit build dependency on bitcoin_p521 so a fresh Makefile build succeeds?

## FND-199934 — Fresh bitcoinkernel build fails on Makefiles without bitcoin_p521 dependency

- Severity: **low** · Reviews: 3
- Full record: [FND-199934](https://shrincs.review/findings/FND-199934/)

With CMake 4.5.2 Unix Makefiles and BUILD_KERNEL_LIB ON static libs, fresh bitcoinkernel build fails: no rule to make target secp521r1.c.o. Prebuilding bitcoin_p521 succeeds; libbitcoinkernel.a then contains secp521r1.c.o, p521.cpp.o and shrincs.cpp.o with symbols defined.

### What is happening

With a fresh build directory, CMake 4.5.2 and the Unix Makefiles generator, a Release static configuration (`-DBUILD_KERNEL_LIB=ON -DBUILD_SHARED_LIBS=OFF`) fails when building the target directly:

`make[3]: *** No rule to make target 'src/crypto/p521/CMakeFiles/bitcoin_p521.dir/secp521r1.c.o', needed by 'lib/libbitcoinkernel.a'.  Stop.`

The generated `src/kernel/CMakeFiles/bitcoinkernel.dir/build.make` makes the archive depend on those object paths but the target-all dependency graph lacks the `bitcoin_p521` target rule. Building `bitcoin_p521` first creates the objects and lets the same command succeed. After that, `libbitcoinkernel.a` contains `secp521r1.c.o`, `p521.cpp.o` and `shrincs.cpp.o` (136 archive members total), and `nm` shows the P521 and SHRINCS API symbols defined in those members; there are no unresolved external p521/shrincs symbols outside the archive.

### Why it matters

A contributor following the branch's documented kernel build from a clean checkout gets a make failure that looks like a missing source or bad generated makefile, even though the pinned object library is present. The workaround is to build `bitcoin_p521` first, so no runtime or consensus defect follows; the exploratory kernel target and Makefile generator scope make this low severity.
