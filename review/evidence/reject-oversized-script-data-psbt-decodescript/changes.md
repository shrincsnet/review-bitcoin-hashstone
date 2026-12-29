# Changes and sources — Reject oversized control blocks in PSBT inputs and unspendable wrappers in decodescript

PSBTInput leaf-script parsing accepts control blocks beyond the 128-node maximum that output tree parsing and consensus already reject. decodescript wraps NONSTANDARD scripts with 48-byte, 66-byte or over-520-byte pushes into p2sh and P2WSH addresses that cannot be spent. The PR adds both checks.

| File | Reason | Findings |
| --- | --- | --- |
| `src/rpc/rawtransaction.cpp` | decodescript now refuses to wrap scripts with pushes over 520 bytes or 48/66-byte keys used with OP_CHECKSIG(VERIFY), and omits the p2sh address for redeem scripts over 520 bytes, because those outputs could never be spent. | [FND-307678](https://shrincs.review/findings/FND-307678/) |