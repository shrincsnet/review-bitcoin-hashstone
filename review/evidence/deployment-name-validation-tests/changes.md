# Changes and sources — Assert valid deployment keys in ApplyDeploymentOptions and test legacy deployment names

ApplyDeploymentOptions silently ignores an unenumerated key, unlike its sibling helpers. Only the unknown name name@2 is tested at startup, not p2mr@, Hashstone@ or tapscript-c2@. Add the assert and the startup-error tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/kernel/chainparams.cpp` | Assert that each activation-height key is a valid deployment before the switch, like DeploymentName does. | [FND-198474](https://shrincs.review/findings/FND-198474/) |
| `test/functional/rpc_blockchain.py` | Add startup failure checks for the old p2mr name, mixed-case Hashstone and tapscript-c2 deployment names. | [FND-199222](https://shrincs.review/findings/FND-199222/) |