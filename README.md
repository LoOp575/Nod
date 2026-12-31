# Nod

Fondasi awal proyek **Hybrid Distributed Node Network** dalam bahasa C.

## Tujuan tahap pertama

Membangun model data dan registry node sebelum menambahkan komunikasi jaringan.

Fitur pada fondasi ini:
- Identitas node terpisah dari alamat IP.
- Struktur `Node` dengan status dan versi.
- Registry berbasis linked list.
- Batas kapasitas registry awal: 10 node.
- Operasi tambah, cari, hapus, tampilkan, dan bersihkan registry.

## Struktur proyek

```text
Nod/
├── README.md
├── docs/
│   └── architecture.md
└── src/
    ├── main.c
    ├── node.h
    ├── registry.h
    └── registry.c
```

## Build dan jalankan

Memerlukan compiler C yang mendukung C11.

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Isrc src/main.c src/registry.c -o nod
./nod
```

## Batasan versi awal

Versi ini belum melakukan discovery, probing, autentikasi jaringan, heartbeat, atau komunikasi antarnode. Data node pada program contoh hanya data lokal untuk menguji model registry.
