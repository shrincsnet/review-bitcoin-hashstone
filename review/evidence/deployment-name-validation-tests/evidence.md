# Recorded evidence — Assert valid deployment keys in ApplyDeploymentOptions and test legacy deployment names

Question: Should ApplyDeploymentOptions assert ValidDeployment like DeploymentName does, and should startup tests reject old and mixed-case deployment names?

## FND-198474 — CChainParams::ApplyDeploymentOptions omits the ValidDeployment assert DeploymentName makes

- Severity: **low** · Reviews: 4
- Full record: [FND-198474](https://shrincs.review/findings/FND-198474/)

At hashstone-rest b469e9c9, CChainParams::ApplyDeploymentOptions (src/kernel/chainparams.cpp L76-99) switches over each BuriedDeployment key without the ValidDeployment assert that sibling DeploymentName and the status helpers make; an unenumerated key matches no case and is silently ignored.

### What is happening

This is about the node implementation, not the SHRINCS specification. BuriedDeployment has fixed underlying type int16_t, so a cast value outside the six enumerators is defined and can enter the activation-height map, a public field of the kernel options. ApplyDeploymentOptions has no assertion, so such a key matches no case and is silently skipped. DeploymentName aborts for the same value in assertion-enabled builds. The sibling SoftForkDescPushBack is guarded because its first call, DeploymentEnabled, asserts.

### Why it matters

Every caller in the tree passes valid keys today: command-line parsing inserts only values returned by GetBuriedDeployment. A kernel library caller constructing the options directly can pass an unenumerated key; its activation height is then neither rejected nor applied, leaving the compiled-in height in place. No current consensus behaviour changes.

## FND-199222 — Startup tests omit old and mixed-case deployment names

- Severity: **informational** · Reviews: 3
- Full record: [FND-199222](https://shrincs.review/findings/FND-199222/)

Only rpc_blockchain.py tests an unknown -testactivationheight name (name@2); no test passes p2mr@, Hashstone@, or tapscript-c2@ and checks the Invalid name startup error. Exact lowercase hashstone matching is pinned by code reading but not by alias or case regression tests.

### What is happening

No pinned unit, functional or fuzz test passes -testactivationheight=p2mr@H, -testactivationheight=Hashstone@H or -testactivationheight=tapscript-c2@H and asserts the Invalid name startup error. The former p2mr name and the mixed-case and component names are therefore rejected only by code inspection, not pinned by a regression test.

### Why it matters

A later alias or case-insensitive change to GetBuriedDeployment could accept an old or mistyped deployment name while every current test still passes. The pinned parser is correct; this is a startup-contract coverage gap.
