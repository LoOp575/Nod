# Nod baseline provenance

## Baseline identity

- Repository: `LoOp575/Nod`
- Baseline branch: `archive`
- Baseline commit: `49b11ec487b770146e11eb9c690e3e3166f57a81`
- Captured source files: 10
- Digest algorithm: SHA-256
- Manifest: `archive/MANIFEST.json`
- Checksum list: `archive/SHA256SUMS`

The baseline branch was created at the exact commit above. It preserves the project state before archival-integrity tooling is added. The baseline is a source-control reference, not a claim that the software is complete, secure, or production-ready.

## Scope

The manifest covers the ten tracked text files present in the baseline commit: the project README, architecture document, C source/header files, and the two existing tests. It intentionally does not include later development files or the archival metadata added on the development branch.

## Chain of custody

1. The baseline commit was read from the repository's `main` branch.
2. Each listed file was fetched from that exact commit.
3. File byte lengths and SHA-256 digests were recorded in the manifest.
4. Git blob identifiers were recorded to bind each manifest entry to the corresponding object in the baseline commit.
5. The `archive` branch was created directly from that commit.

## Trust limitation

A checksum detects accidental or unauthorized content changes only when the expected manifest is trusted. Because the manifest and checksums live in the same repository, they are not an independent signature. For stronger provenance, sign the baseline commit or publish the manifest digest through a separately controlled channel.
