# Reproduction — Regenerate P-521 Schnorr vector JSON to include all 23 CSV rows

Pinned source commit: `50004e9dcfe7e6350e0bea4981dc7e67b986c1a2` (`bitcoin-hashstone/bitcoin`).

## Files changed

- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `bip-p521-schnorr/gen_vectors.py:79-84` (`final four negative rows: 67-byte key, 133-byte sig, x = p with parity bit, s = 0`) — FND-186062
- `bip-p521-schnorr/test-vectors.csv:21-24` (`CSV rows 19-22 omitted from the node JSON`) — FND-186062
- `src/test/data/p521_schnorr_vectors.json:2-20` (`19 committed rows matching CSV rows 0-18 only`) — FND-186062
- `src/test/p521_tests.cpp:54-70` (`library_vectors claims every CSV vector but asserts rows == 19, valid == 5`) — FND-186062

## Suggested fix for FND-186062

Regenerate p521_schnorr_vectors.json from gen_vectors.py with all 23 rows,
update the assertions to 23 rows and 5 valid, and keep JSON and CSV in sync.
