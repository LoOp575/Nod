# Nod

Nod is an experimental C project for a hybrid, centrally managed node network.

## Current stage

The first stage implements a local node data model and an in-memory registry. It does not yet perform network discovery, remote probing, authentication, heartbeat exchange, or peer communication.

## Project structure

- `src/node.h`: node data structure and state definitions.
- `src/registry.h`: registry interface and capacity.
- `src/registry.c`: linked-list registry implementation.
- `src/main.c`: small local demonstration.
- `tests/test_registry.c`: registry behavior tests.
- `docs/architecture.md`: high-level architecture and roadmap.

## Build and run

On Linux or Android/Termux with a C compiler:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc src/main.c src/registry.c -o nod
./nod
```

The registry validates IPv4 and IPv6 literals with `inet_pton`, provided by the platform networking headers.

## Run tests

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_registry.c src/registry.c -o test_registry
./test_registry
```

## Registry initialization contract

Always zero-initialize a registry before its first initialization:

```c
Registry registry = {0};
registry_init(&registry);
```

Calling `registry_init()` again on an initialized registry is a no-op, preventing allocated nodes from being lost. `registry_destroy()` frees all nodes and leaves the empty registry initialized and reusable.

The current registry is local process memory only. It is not a network scanner or a distributed registry yet.
