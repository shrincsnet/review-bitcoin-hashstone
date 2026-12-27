# Reproduction — Assert valid deployment keys in ApplyDeploymentOptions and test legacy deployment names

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/kernel/chainparams.cpp`
- `test/functional/rpc_blockchain.py`

## Cited source locations

- `src/kernel/chainparams.cpp:76-99` (`CChainParams::ApplyDeploymentOptions switch over BuriedDeployment, no assert and no default`) — FND-198474
- `src/kernel/chainparams.h:140-143` (`DeploymentOptions::activation_heights unordered_map keyed by BuriedDeployment`) — FND-198474
- `src/deploymentinfo.cpp:18-36` (`DeploymentName asserts ValidDeployment at line 20`) — FND-198474
- `src/consensus/params.h:26-39` (`BuriedDeployment enum and ValidDeployment predicate`) — FND-198474
- `src/rpc/blockchain.cpp:1321-1334` (`SoftForkDescPushBack calls DeploymentEnabled first`) — FND-198474
- `src/deploymentinfo.cpp:18-53` (`DeploymentName and exact-string GetBuriedDeployment`) — FND-199222
- `test/functional/rpc_blockchain.py:181-193` (`only startup invalid-name test uses name@2`) — FND-199222
- `test/functional/feature_p2mr.py:280-284` (`valid lowercase hashstone restart usage`) — FND-199222
- `test/functional/feature_tapscript_c2.py:479-483` (`valid lowercase hashstone restart usage`) — FND-199222

## Suggested fix for FND-198474

Add the same ValidDeployment assertion at the start of ApplyDeploymentOptions, or before the switch inside the loop, matching DeploymentName and the status helpers.

## Suggested fix for FND-199222

Add startup-error assertions in rpc_blockchain.py for -testactivationheight=p2mr@H, Hashstone@H and tapscript-c2@H, each expecting the Invalid name message from the pinned parser.
