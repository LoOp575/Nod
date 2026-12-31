# Nod

Nod is an experimental C project for a hybrid, centrally managed node network.

## Current stage

The project contains:
- A local in-memory node registry.
- A local interface monitor for IPv4/IPv6 addresses and interface flags.
- A versioned TCP message frame with bounded payloads and complete read/write loops.
- A development controller listener bound exclusively to IPv4 loopback (127.0.0.1).

The listener is for local protocol experiments. Authentication, encryption, heartbeat scheduling, and multi-node authorization are not implemented. Received frames are parsed as Nod messages only; they are not treated as commands or files.

## Project structure

- `src/node.h`: node data structure and state definitions.
- `src/registry.h`, `src/registry.c`: linked-list registry.
- `src/interface.h`, `src/interface.c`: local network interface snapshot.
- `src/protocol.h`, `src/protocol.c`: Nod wire-header encoding and validation.
- `src/transport.h`, `src/transport.c`: outbound TCP connection and bounded frame I/O.
- `src/listener.h`, `src/listener.c`: loopback-only TCP listen/accept functions.
- `src/main.c`: local demonstration.
- `tests/test_registry.c`: registry behavior tests.
- `tests/test_interface.c`: local interface snapshot tests.
- `tests/test_protocol.c`: protocol header tests.
- `tests/test_listener.c`: loopback TCP frame exchange test.
- `docs/architecture.md`: high-level architecture and roadmap.

## Build and run

On Linux or Android/Termux with a C compiler:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc src/main.c src/registry.c src/interface.c -o nod
./nod
```

## Run tests

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_registry.c src/registry.c -o test_registry
./test_registry

cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_interface.c src/interface.c -o test_interface
./test_interface

cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_protocol.c src/protocol.c -o test_protocol
./test_protocol

cc -std=c11 -Wall -Wextra -Wpedantic -Isrc tests/test_listener.c src/listener.c src/transport.c src/protocol.c -o test_listener
./test_listener
```

## TCP flow

The development flow mirrors the standard socket lifecycle:

1. `nod_tcp_listen_loopback("0", backlog)` creates a TCP listener on 127.0.0.1. Service `0` asks the operating system to choose an available port.
2. `nod_tcp_accept_one(fd)` accepts one local client connection.
3. `nod_frame_receive()` reads a complete, validated Nod frame.
4. The outbound side uses `nod_tcp_connect()` and `nod_frame_send()`.

The frame header is 12 bytes and the payload limit is 4096 bytes. The listener deliberately does not bind to a LAN or public interface. It does not execute received content, launch a shell, or write received payloads to disk.

## Registry initialization

Always zero-initialize a registry before its first initialization:

```c
Registry registry = {0};
registry_init(&registry);
```

Calling `registry_init()` again on an initialized registry is a no-op. `registry_destroy()` frees all nodes and leaves the empty registry initialized and reusable.
