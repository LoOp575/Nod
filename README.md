# Nod

Nod is an experimental C project for a hybrid, centrally managed node network.

## Current stage

The project contains:
- A local in-memory node registry.
- A local interface monitor for IPv4/IPv6 addresses and interface flags.
- A TCP transport foundation with a bounded, versioned message frame. The transport does not execute commands or write received payloads to files.

Authentication, encryption, controller service, heartbeat scheduling, and peer communication are not implemented yet.

## Project structure

- `src/node.h`: node data structure and state definitions.
- `src/registry.h`, `src/registry.c`: linked-list registry.
- `src/interface.h`, `src/interface.c`: local network interface snapshot.
- `src/protocol.h`, `src/protocol.c`: Nod wire-header encoding and validation.
- `src/transport.h`, `src/transport.c`: outbound TCP connection and bounded frame I/O.
- `src/main.c`: local demonstration.
- `tests/test_registry.c`: registry behavior tests.
- `tests/test_interface.c`: local interface snapshot tests.
- `tests/test_protocol.c`: protocol header tests.
- `docs/architecture.md`: high-level architecture and roadmap.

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

cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_protocol.c src/protocol.c -o test_protocol
./test_protocol
```

## TCP transport API

`nod_tcp_connect(host, service)` opens an outbound TCP connection and returns a socket descriptor or `-1`. `nod_frame_send()` and `nod_frame_receive()` exchange one Nod frame over an already-connected socket. Frames have a 12-byte header, a known message type, and a payload limit of 4096 bytes.

The transport is a foundation only. It does not provide peer authentication, encryption, a server, retries, timeouts, or heartbeat policy. Do not expose it to untrusted networks until those controls are designed and implemented.

## Registry initialization

Always zero-initialize a registry before its first initialization:

```c
Registry registry = {0};
registry_init(&registry);
```

Calling `registry_init()` again on an initialized registry is a no-op. `registry_destroy()` frees all nodes and leaves the empty registry initialized and reusable.
