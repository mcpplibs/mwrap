# Test vectors

`cacophony.json`: the vectors of [cacophony](https://github.com/haskell-cryptography/cacophony) (commit 8ee9d41e,
`vectors/cacophony.txt`, Unlicense) whose patterns Noise-C implements and that use no pre-shared key: the fifteen
fundamental patterns (N, K, X, NN, NK, NX, XN, XK, XX, KN, KK, KX, IN, IK, IX) with 25519 and 448, ChaChaPoly and
AESGCM, SHA256, SHA512, BLAKE2s and BLAKE2b — 240 of its 944, each object unchanged, one to a line. Left out: the
deferred patterns (NK1, X1X, ...) and the `psk` modifiers of Noise revision 32 and later, which Noise-C (revision 30:
the `NoisePSK_` prefix) does not implement.
