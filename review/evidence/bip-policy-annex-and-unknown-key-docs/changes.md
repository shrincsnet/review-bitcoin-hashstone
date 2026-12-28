# Changes and sources — Document annex and unknown-key relay policy in the 0xc2 BIP

The Policy text claims the reference implementation does three things, but the node also rejects any P2MR spend carrying an annex. Separately, an unknown key length is rejected by relay policy even with an empty signature, which the text never says. Add both statements so that a second implementation matches the node.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | Comment states that unknown key types are policy-rejected even when the signature is empty. | [FND-195124](https://shrincs.review/findings/FND-195124/) |
| `src/policy/policy.cpp` | Comment states that a P2MR annex is non-standard for all leaf versions, including 0xc2. | [FND-196772](https://shrincs.review/findings/FND-196772/) |