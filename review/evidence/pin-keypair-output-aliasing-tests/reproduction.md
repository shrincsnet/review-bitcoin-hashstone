# Reproduction — Add tests for secp521r1 keypair getters with aliased output buffers

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/secp521r1/p521/src/modules/extrakeys/main_impl.h`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/secp521r1/p521/src/modules/extrakeys/main_impl.h:64-80` (`secp521r1_keypair_sec and secp521r1_keypair_pub: memset output L67/L76 before memcpy L69/L78`) — FND-390416
- `src/secp521r1/p521/src/p521_impl.h:288-307` (`secp521r1_ec_pubkey_parse: parses input L299 before memset L300 for overlap`) — FND-390416
- `src/secp521r1/p521/src/p521_impl.h:722-738` (`secp521r1_ec_pubkey_tweak_add: applies tweak L732 before memset L733 for overlap`) — FND-390416
- `src/secp521r1/p521/include/secp521r1_extrakeys.h:23-33` (`exported declarations of secp521r1_keypair_sec and secp521r1_keypair_pub, no non-overlap requirement`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:551-557` (`keypair_pub call: local pk3 L553 and kp3 L552`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:619-636` (`keypair_pub calls: local pkA/kpA L620-621 and pkB/kpB`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:823-848` (`keypair_pub call: local pk_in2 L823 and kp_in2 L824`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:1052-1091` (`keypair_sec calls sk_out L1082 and sk_t L1091, keypair_pub call rec_pk L1086; kp L1055, rec_pk L1052`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:1113-1169` (`kp_sec_fn assigned L1117 and called with out66 L1115 and NULL keypair at L1169`) — FND-390416
- `src/secp521r1/p521/src/test_verify.c:1296-1314` (`keypair_pub calls: local pk1/kp1 and pk2/kp2 L1296-1297`) — FND-390416
- `src/test/p521_tests.cpp:1-1` (`file-level search: zero calls to secp521r1_keypair_sec or secp521r1_keypair_pub`) — FND-390416
- `src/test/shrincs_tests.cpp:1-1` (`file-level search: zero calls to either getter`) — FND-390416

## Suggested fix for FND-390416

Add a test that passes the keypair's own secret buffer as the output of the secret getter, and one that places the public-key output over the keypair's public half, comparing each with a copy made beforehand.
