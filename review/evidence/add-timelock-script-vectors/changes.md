# Changes and sources — Add CLTV/CSV and amount-binding vectors for 0xc2 and P2MR leaves

Every row currently uses version 2, lock time 0, sequence 0 and two amounts, so no timelock opcode ever runs. Add signed rows with non-zero lock time, sequence and a distinct amount, plus failure twins that change exactly one field after signing.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/pq_script_assets_tests.cpp` | Adds a test that alters the lock time, input sequence or spent amount of two signed 0xc2 vectors and requires the altered spends to fail, covering the amount/lock time/sequence binding part of the finding. | [FND-328675](https://shrincs.review/findings/FND-328675/) |