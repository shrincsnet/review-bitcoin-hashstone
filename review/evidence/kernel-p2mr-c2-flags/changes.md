# Changes and sources — Expose P2MR and TAPSCRIPT_C2 verification flags in libbitcoinkernel

btck_ScriptVerificationFlags_ALL omits bits 21 and 22, so the kernel verifier accepts any P2MR spend and any 0xc2 leaf spend. The fix exposes both flags, requires spent outputs when P2MR is enabled, and adds kernel tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/kernel/bitcoinkernel.h` | Add P2MR and TAPSCRIPT_C2 flag constants and include them in the all-flags mask so callers can request their validation. | [FND-192970](https://shrincs.review/findings/FND-192970/) |
| `src/kernel/bitcoinkernel.cpp` | Require spent outputs when the P2MR flag is set, as is already done for Taproot. | [FND-192970](https://shrincs.review/findings/FND-192970/) |