# Test data

The three KTX2 files are upstream's test fixtures from the v2_50 release (`test_files/`), retained from
the moved wrapper; their sources and SHA-256 are recorded in the compat package's upstream record
(`upstreams/basis_universal/upstream.toml` documents the release archive):

- `kodim23.ktx2` — ETC1S photograph (768 x 512), `0eb567d4e19be85562c74a77067631b7804d4042cc2ff78e161dc5915f8390a8`
- `base_xuastc_zstd.ktx2` — XUASTC with Zstandard (512 x 512), `65d618f9216b83624f9dae3acfb944e8a3938c2267c5245c348a1267bf7691a5`
- `base_xuastc_arith.ktx2` — the same picture with the arithmetic coder, `6e6d055e74a2a2068baad8882dbcbe1be6ab7fd00f6818a5b1b063dc2aa579ab`
