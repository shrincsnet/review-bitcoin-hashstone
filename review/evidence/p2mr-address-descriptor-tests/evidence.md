# Recorded evidence — Add addr() round-trip and getaddressinfo tests for P2MR outputs

Question: Should P2MR address handling be tested end to end, covering addr() parsing and re-printing and getaddressinfo wallet states?

## FND-189368 — Three script tests omit the addr() round trip for P2MR addresses

- Severity: **informational** · Reviews: 3
- Full record: [FND-189368](https://shrincs.review/findings/FND-189368/)

The P2MR tests check a script type and an address prefix. A descriptor can be printed during decodescript without any test parsing that text, expanding it back to the original 34 bytes and comparing the complete checksummed descriptor.

### What is happening

This concerns the Bitcoin Hashstone tests. The two C++ files and feature_p2mr.py leave the return trip from an addr() string unchecked. The functional test asks the node to decode a script and checks its type, but never reads the descriptor the node prints.

### Why it matters

A change that reverses the program bytes only in AddressDescriptor::MakeScripts would send a caller to a different output. The existing checks start with a script and could still pass.

## FND-198969 — No P2MR test calls getaddressinfo for untracked or tracked wallet states

- Severity: **informational** · Reviews: 3
- Full record: [FND-198969](https://shrincs.review/findings/FND-198969/)

At hashstone b469e9c9, no cited P2MR test calls getaddressinfo. feature_p2mr.py gives tree.spk to MiniWallet and checks only the decodescript type for address display; unit tests stop at destination and prefix. No test covers untracked, addr(), raw(), the requested fields, or a 31-byte v2 control.

### What is happening

This is about the Bitcoin node implementation, not SHRINCS itself. No cited P2MR test calls getaddressinfo. The descriptor wallet's exact-script ownership check and the generic witness-unknown destination path define expected values for an untracked wallet and for watch-only addr() and raw() imports, but no test exercises them. No test checks the OP_2 script field, ismine false or true, solvable false, omitted or deprecated-false iswatchonly, absent pubkey and embedded fields, or a 31-byte version-2 control.

### Why it matters

A change that gave version-2 outputs a dedicated destination or special-cased 32-byte programs in the wallet address RPC would alter these fields while every current P2MR test still passed, because existing checks cover spending, relay and decodescript only.
