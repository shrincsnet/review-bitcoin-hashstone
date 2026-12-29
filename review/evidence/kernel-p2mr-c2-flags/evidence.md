# Recorded evidence — Expose P2MR and TAPSCRIPT_C2 verification flags in libbitcoinkernel

Question: Should libbitcoinkernel include SCRIPT_VERIFY_P2MR and SCRIPT_VERIFY_TAPSCRIPT_C2 in its public flag set so that btck_script_pubkey_verify rejects invalid P2MR and 0xc2 spends?

## FND-192970 — libbitcoinkernel omits P2MR and TAPSCRIPT_C2 flags, accepting unvalidated P2MR and 0xc2 spends

- Severity: **low** · Reviews: 3
- Full record: [FND-192970](https://shrincs.review/findings/FND-192970/)

At bitcoin-hashstone/bitcoin b469e9c9, libbitcoinkernel omits SCRIPT_VERIFY_P2MR (bit 21) and SCRIPT_VERIFY_TAPSCRIPT_C2 (bit 22) from btck_ScriptVerificationFlags_ALL (0x00020e15) and asserts on other bits, so btck_script_pubkey_verify accepts any P2MR spend and any Taproot 0xc2 leaf spend.

### What is happening

The C kernel library's standalone script check (`btck_script_pubkey_verify`) omits both flags from its public flag mask and aborts via an assertion if a caller passes any bit outside that mask. Under its maximum allowed flags, the interpreter treats every Pay-to-Merkle-Root output as an unknown witness program and every Taproot `0xc2` leaf as an unknown leaf version, returning valid without checking the witness, script, or signatures.

### Why it matters

Low severity. External callers using the kernel library's standalone script check on a Hashstone network will accept forged or empty Pay-to-Merkle-Root spends and forged Taproot `0xc2` script-path spends, disagreeing with node consensus. Impact stays low because the library is experimental and optional, while node and kernel block validation enable both flags internally.
