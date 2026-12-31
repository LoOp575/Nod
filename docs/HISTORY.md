# Nod project history

This document records repository milestones. It does not rewrite or replace Git history.

## Baseline

- `49b11ec487b770146e11eb9c690e3e3166f57a81`: initial archival baseline used for the integrity-verification system.
- The baseline contains the local node registry, local interface snapshot, project documentation, and their tests.

## Development policy

- Preserve the `archive` branch as the baseline reference.
- Add features on development branches and merge them through reviewed pull requests.
- Do not rewrite the baseline commit or force-update the archive branch.
- Record material architecture and data-format changes in this file and the changelog.
