#!/usr/bin/env python3
# Copyright (c) 2026 The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test the mempool around the activation of hashstone (BIP 360, bip-tapscript-c2).

With -testactivationheight=hashstone@H, block H is the first that the rules
apply to, so the mempool applies them once the tip is at H - 1.

- Before that, a node with default policy refuses every spend of a P2MR
  output and of a leaf of version 0xc2 as non-standard.
- A node that accepts non-standard transactions must still refuse the spends
  that the rules will make invalid: a transaction that stays in the mempool
  across the activation would make the node's block templates invalid.
- From a tip at H - 1, valid spends relay and invalid ones are refused.
"""

from test_framework.key import compute_xonly_pubkey
from test_framework.messages import (
    COutPoint,
    CTransaction,
    CTxIn,
    CTxInWitness,
    CTxOut,
)
from test_framework.script import (
    CScript,
    LEAF_VERSION_TAPSCRIPT,
    LEAF_VERSION_TAPSCRIPT_C2,
    OP_1,
    OP_2,
    OP_FALSE,
    taproot_construct,
    taproot_tree_helper,
)
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal
from test_framework.wallet import MiniWallet

AMOUNT = 100_000
FEE = 10_000

ERR_EVAL_FALSE = "Script evaluated without error but finished with a false/empty top stack element"
ERR_WITNESS_VERSION = "Witness version reserved for soft-fork upgrades"

# name: (leaf version, script, whether a spend is valid once hashstone is active)
LEAVES = {
    "c0_true": (LEAF_VERSION_TAPSCRIPT, CScript([OP_1]), True),
    "c0_false": (LEAF_VERSION_TAPSCRIPT, CScript([OP_FALSE]), False),
    "c2_true": (LEAF_VERSION_TAPSCRIPT_C2, CScript([OP_1]), True),
    "c2_false": (LEAF_VERSION_TAPSCRIPT_C2, CScript([OP_FALSE]), False),
}


class MempoolHashstoneActivationTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True

    def restart(self, height, *, nonstandard):
        args = [f"-testactivationheight=hashstone@{height}"]
        if nonstandard:
            args.append("-acceptnonstdtxn=1")
        self.restart_node(0, extra_args=args)
        info = self.nodes[0].getdeploymentinfo()["deployments"]["hashstone"]
        assert_equal((info["type"], info["height"]), ("buried", height))
        return info["active"]

    def spend(self, utxo, name, kind="p2mr"):
        """A spend of one of the funded outputs by the leaf name.

        kind is "p2mr" for witness v2 outputs and "tap" for witness v1 Taproot outputs.
        """
        version, script, _ = LEAVES[name]
        tx = CTransaction()
        tx.version = 2
        tx.vin = [CTxIn(utxo)]
        tx.vout = [CTxOut(AMOUNT - FEE, self.wallet.get_output_script())]
        tx.wit.vtxinwit = [CTxInWitness()]
        tx.wit.vtxinwit[0].scriptWitness.stack = [bytes(script), self.controls[kind][name]]
        return tx

    def accept(self, utxo, name, kind="p2mr"):
        return self.nodes[0].testmempoolaccept([self.spend(utxo, name, kind).serialize().hex()])[0]

    def run_test(self):
        node = self.nodes[0]
        self.wallet = MiniWallet(node)
        self.generate(self.wallet, 101)

        leaves, root = taproot_tree_helper([(name, script, version) for name, (version, script, _) in LEAVES.items()])
        self.branches = {name: branch for name, _, _, branch, _ in leaves}
        spk = CScript([OP_2, root])
        # Witness v1 Taproot output carrying the same leaves.
        internal_key = compute_xonly_pubkey((1).to_bytes(32, 'big'))[0]
        tap_info = taproot_construct(internal_key, [(name, script, version) for name, (version, script, _) in LEAVES.items()])
        self.controls = {
            "p2mr": {name: bytes([LEAVES[name][0] | 1]) + self.branches[name] for name in LEAVES},
            "tap": {
                name: bytes([leaf.version + (1 if tap_info.negflag else 0)]) + tap_info.internal_pubkey + leaf.merklebranch
                for name, leaf in tap_info.leaves.items()
            },
        }
        utxos = []
        for _ in range(4):
            sent = self.wallet.send_to(from_node=node, scriptPubKey=spk, amount=AMOUNT)
            utxos.append(COutPoint(int(sent["txid"], 16), sent["sent_vout"]))
        sent = self.wallet.send_to(from_node=node, scriptPubKey=tap_info.scriptPubKey, amount=AMOUNT)
        tap_utxo = COutPoint(int(sent["txid"], 16), sent["sent_vout"])
        self.generate(node, 1)

        height = node.getblockcount() + 4
        self.log.info(f"Activation at height {height}; the tip is at {node.getblockcount()}")

        self.log.info("Before activation, default policy refuses every P2MR spend")
        assert not self.restart(height, nonstandard=False)
        for name in LEAVES:
            res = self.accept(utxos[0], name)
            assert not res["allowed"] and ERR_WITNESS_VERSION in res["reject-reason"], (name, res)

        self.log.info("Before activation, a node that accepts non-standard transactions refuses what activation makes invalid")
        assert not self.restart(height, nonstandard=True)
        for name, (_, _, valid) in LEAVES.items():
            res = self.accept(utxos[0], name)
            if valid:
                assert res["allowed"], (name, res)
            else:
                assert not res["allowed"] and ERR_EVAL_FALSE in res["reject-reason"], (name, res)
        # A valid spend enters the mempool and is mined before activation.
        early = self.spend(utxos[0], "c2_true")
        node.sendrawtransaction(early.serialize().hex())
        self.generate(node, 1)
        assert_equal(node.getrawmempool(), [])
        assert_equal(node.getblockcount(), height - 3)

        self.log.info("With the tip at H - 2 nothing has changed")
        assert not self.restart(height, nonstandard=False)
        self.generate(node, 1)
        assert_equal(node.getblockcount(), height - 2)
        res = self.accept(utxos[1], "c2_true")
        assert not res["allowed"] and ERR_WITNESS_VERSION in res["reject-reason"], res
        for name in ["c2_true", "c2_false"]:
            res = self.accept(tap_utxo, name, "tap")
            assert not res["allowed"], (name, res)
        assert self.accept(tap_utxo, "c0_true", "tap")["allowed"]
        assert not self.accept(tap_utxo, "c0_false", "tap")["allowed"]

        self.log.info("A valid spend admitted at H - 2 stays in the mempool across an empty block H - 1")
        assert not self.restart(height, nonstandard=True)
        pending_txid = node.sendrawtransaction(self.spend(utxos[3], "c2_true").serialize().hex())
        node.generateblock(self.wallet.get_address(), [])
        assert_equal(node.getblockcount(), height - 1)
        assert_equal(node.getrawmempool(), [pending_txid])

        self.log.info("With the tip at H - 1 the mempool applies the rules")
        assert node.getdeploymentinfo()["deployments"]["hashstone"]["active"]
        for nonstandard in [False, True]:
            self.restart(height, nonstandard=nonstandard)
            self.wait_until(lambda: pending_txid in node.getrawmempool())
            for kind, outpoint in [("p2mr", utxos[1]), ("tap", tap_utxo)]:
                for name, (_, _, valid) in LEAVES.items():
                    res = self.accept(outpoint, name, kind)
                    if valid:
                        assert res["allowed"], (kind, name, nonstandard, res)
                    else:
                        assert not res["allowed"] and ERR_EVAL_FALSE in res["reject-reason"], (kind, name, nonstandard, res)

        self.log.info("Block H contains valid spends of both leaf versions")
        txids = [node.sendrawtransaction(self.spend(utxos[1], "c2_true").serialize().hex()),
                 node.sendrawtransaction(self.spend(utxos[2], "c0_true").serialize().hex()),
                 pending_txid]
        block = node.getblock(self.generate(node, 1)[0])
        assert_equal(block["height"], height)
        assert all(txid in block["tx"] for txid in txids)
        assert_equal(node.getrawmempool(), [])


if __name__ == '__main__':
    MempoolHashstoneActivationTest(__file__).main()
