# Changes and sources — Make bitcoinkernel depend on bitcoin_p521 in CMake

With Unix Makefiles and a static kernel library, a fresh build fails with no rule to make secp521r1.c.o because the p521 objects are not built first. Adding an explicit dependency fixes it.

| File | Reason | Findings |
| --- | --- | --- |
| `src/kernel/CMakeLists.txt` | Add add_dependencies(bitcoinkernel bitcoin_p521) so the P-521 objects are built before the kernel archive is assembled on Makefile generators. | [FND-199934](https://shrincs.review/findings/FND-199934/) |