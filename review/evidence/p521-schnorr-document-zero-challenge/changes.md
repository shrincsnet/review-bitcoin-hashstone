# Changes and sources — Document that a zero challenge (e = 0) is not special in the P-521 Schnorr draft

The draft says k = 0 is rejected and explains why no vector has it, but is silent on e = 0. Add a short note after Verification and in the vector list.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p521.py` | Documents in verify() that e = 0 is deliberately not rejected, that step 6 then requires s*G = R, and that no vector can reach it. This mirrors the existing remark about a zero nonce. | [FND-189703](https://shrincs.review/findings/FND-189703/) |