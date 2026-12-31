# Nod

Nod is an experimental C project for a hybrid, centrally managed node network.

## Current stage

The project contains:
- A local in-memory node registry.
- A local interface monitor that reads IPv4/IPv6 addresses, netmasks, prefix lengths, and interface flags from the operating system.

It does not perform network scanning, gateway enumeration, remote probing, authentication, heartbeat exchange, or peer communication in the baseline.

## Project structure

- `src/node.h`: node data structure and state definitions.
- `src/registry.h`, `src/registry.c`: linked-list registry.
- `src/interface.h`, `src/interface.c`: local network interface snapshot.
- `src/main.c`: local demonstration.
- `tests/test_registry.c`: registry behavior tests.
- `tests/test_interface.c`: local interface snapshot tests.
- `docs/architecture.md`: high-level architecture and roadmap.
- `archive/`: immutable source-baseline identity, manifest, and SHA-256 sums.
- `scripts/verify_baseline.py`: read-only baseline verifier.
- `docs/ARCHIVAL_INTEGRITY.md`: archival policy and verification details.

## Build and run

On Linux or Android/Termux with a C compiler:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc src/main.c src/registry.c src/interface.c -o nod
./nod
```

The interface monitor uses `getifaddrs()` and reads only addresses assigned to the local machine.

## Run tests

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_registry.c src/registry.c -o test_registry
./test_registry

cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_interface.c src/interface.c -o test_interface
./test_interface
```

## Verify source integrity

Requirements: Python 3.8+ and Git.

```sh
sh scripts/verify-baseline.sh
```

For the additional remote archive-branch check:

```sh
python3 -B scripts/verify_baseline.py --require-archive-ref
```

The verifier is read-only. It checks the pinned baseline Git objects, their sizes and SHA-256 digests, Git blob IDs and modes, commit ancestry, and checksum-list consistency. It intentionally ignores working-tree edits on development branches. See [docs/ARCHIVAL_INTEGRITY.md](docs/ARCHIVAL_INTEGRITY.md).

## Registry initialization

Always zero-initialize a registry before its first initialization:

```c
Registry registry = {0};
registry_init(&registry);
```

Calling `registry_init()` again on an initialized registry is a no-op. `registry_destroy()` frees all nodes and leaves the empty registry initialized and reusable.
