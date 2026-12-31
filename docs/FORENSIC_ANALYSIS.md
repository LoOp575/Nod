# Nod source inventory and technical review

## Scope

This inventory describes the baseline Nod source tree. It is a software-maintenance record, not a behavioral analysis of unrelated historical malware.

## Files

| Path | Responsibility |
|---|---|
| `src/node.h` | Node data model and state definitions |
| `src/registry.h`, `src/registry.c` | Bounded in-memory node registry and validation |
| `src/interface.h`, `src/interface.c` | Read-only snapshot of interfaces configured on the local host |
| `src/main.c` | Local demonstration entry point |
| `tests/test_registry.c` | Registry behavior tests |
| `tests/test_interface.c` | Local interface snapshot tests |
| `docs/architecture.md` | Architecture and development roadmap |

## Review boundaries

- The interface module reads local operating-system interface information. It is not a remote scanner.
- The registry validates and stores node records in memory. It is not a credential store.
- This baseline does not contain remote command execution, remote file execution, persistence, propagation, or stealth functionality.
- Later protocol and listener work remains separate from this baseline until independently reviewed and merged.

## Integrity model

The manifest records each baseline file's byte length, SHA-256 digest, Git blob object ID, and file mode. The verifier checks both the checked-out file and the corresponding object in the pinned baseline commit.
