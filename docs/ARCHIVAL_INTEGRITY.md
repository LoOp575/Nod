# Archival integrity workflow

## Branch model

- `archive`: immutable baseline branch, initially pinned to `49b11ec487b770146e11eb9c690e3e3166f57a81`.
- `main`: integration branch for reviewed work.
- `feat/*`, `fix/*`, `audit/*`: short-lived development branches.

The archive branch is not a place for ordinary development. Do not force-push it or add feature commits to it. Protect it with repository branch rules where available.

## Files

- `archive/BASELINE.json`: baseline identity and policy.
- `archive/MANIFEST.json`: per-file size, SHA-256, Git blob ID, and mode.
- `archive/SHA256SUMS`: conventional SHA-256 checksum list.
- `scripts/verify_baseline.py`: read-only verifier.
- `scripts/verify-baseline.sh`: shell entry point.
- `.github/workflows/archive-integrity.yml`: CI verification.

## Run locally

Requirements: Python 3.8+ and Git.

```sh
sh scripts/verify-baseline.sh
```

To also require the remote archive branch reference:

```sh
python3 -B scripts/verify_baseline.py --require-archive-ref
```

## What the verifier checks

1. Manifest and baseline metadata agree.
2. Every listed path is relative, unique, regular, and present.
3. Worktree file size and SHA-256 match the manifest.
4. The pinned baseline commit exists and is an ancestor of the current HEAD.
5. Each baseline Git blob ID matches the manifest.
6. The SHA256SUMS file exactly represents the manifest entries.
7. When requested, `refs/remotes/origin/archive` points to the pinned baseline commit.

The verifier never writes, deletes, executes, or repairs project files. A failed check exits non-zero and reports the failing path or invariant.

## Security and trust notes

- SHA-256 is used for modern integrity checking. Legacy MD5/SHA-1 are intentionally not used.
- A checksum is not a digital signature. If an attacker can replace both a source file and its manifest, the pair can be made to agree.
- Protect the archive branch and review manifest changes. For independent authenticity, sign the baseline commit or distribute the manifest digest through a separate trusted channel.
- CI checks integrity; it does not prove the application is free of bugs or vulnerabilities.
