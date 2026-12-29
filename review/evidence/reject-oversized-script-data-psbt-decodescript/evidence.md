# Recorded evidence — Reject oversized control blocks in PSBT inputs and unspendable wrappers in decodescript

Question: Should PSBT input parsing reject control blocks deeper than 128, and should decodescript refuse to wrap scripts that consensus makes unspendable?

## FND-304908 — PSBT input leaf script accepts control blocks deeper than 128

- Severity: **informational** · Reviews: 2
- Full record: [FND-304908](https://shrincs.review/findings/FND-304908/)

PSBTInput leaf-script parsing checks only a 34-byte minimum and 32-byte steps, so control blocks deeper than the 128-node maximum are stored, while PSBT output tree parsing rejects depth above 128 and consensus rejects oversized control blocks.

### What is happening

This is about the PSBT parser, not the signature scheme itself. A
control block deeper than 128 nodes can never verify, yet the input
parser accepts and stores one of any depth, while the output parser
enforces the 128 limit.

### Why it matters

Only a little. Consensus rejects oversized control blocks and signing
prefers the smallest stored one, so no valid spend is affected. The
cost is storing, merging and copying data that can never be used.

## FND-307678 — decodescript emits consensus-unspendable p2sh and segwit P2WSH addresses for 0xc2 leaf scripts

- Severity: **low** · Reviews: 2
- Full record: [FND-307678](https://shrincs.review/findings/FND-307678/)

In bitcoin-hashstone/bitcoin (50004e9dcfe7), decodescript (rawtransaction.cpp L519-605) blocks WITNESS_V2_P2MR and OP_CHECKSIGADD/OP_SUCCESSx, yet wraps TxoutType::NONSTANDARD scripts with 48B SHRINCS keys, 66B P-521 keys, or 521-6000B pushes into permanently unspendable p2sh and P2WSH addresses.

### What is happening

In `src/script/solver.cpp` (lines 37 to 48), `MatchPayToPubkey` accepts only 33-byte and 65-byte ECDSA keys. Three valid Tapscript `0xc2` leaf scripts—48-byte SHRINCS `OP_CHECKSIG`, 66-byte P-521 `OP_CHECKSIG`, and 521-to-6,000-byte push scripts—therefore classify as `NONSTANDARD` and pass both `can_wrap` and `can_wrap_P2WSH`. Legacy P2SH and SegWit v0 reject 48-byte and 66-byte keys in ECDSA checks and reject pushes over 520 bytes with `SCRIPT_ERR_PUSH_SIZE`, making the emitted addresses permanently unspendable.

### Why it matters

Yes, at low severity. Callers passing canonical `0xc2` leaf scripts to `decodescript` receive wrapped P2SH and P2WSH addresses that permanently burn any funds sent to them.
