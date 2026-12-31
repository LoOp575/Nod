# Nod: arsitektur tahap awal

## Model

Nod dirancang sebagai jaringan node terdistribusi dengan pola **hybrid**:
- Central controller mengelola registrasi, status, dan kebijakan.
- Node agent melaporkan status kepada controller.
- Komunikasi antarnode hanya diizinkan berdasarkan kebijakan.
- Koneksi lintas jaringan dirancang menggunakan koneksi terautentikasi.

## Tahap implementasi

1. **Data model**: identitas, status, dan registry lokal.
2. **Local interface monitor**: membaca alamat dan status interface milik mesin sendiri.
3. **Local node**: proses node tunggal dengan konfigurasi lokal.
4. **Local controller**: controller mengelola beberapa node dalam satu lingkungan uji.
5. **Multi-node**: beberapa proses node terhubung ke controller.
6. **Cross-network**: koneksi terenkripsi dan autentikasi node.
7. **Hybrid communication**: komunikasi antarnode dengan izin controller.

## Data node saat ini

| Field | Makna |
|---|---|
| `id` | Identitas logis node, unik dalam registry |
| `name` | Nama yang dapat dibaca manusia |
| `ip` | Alamat jaringan yang diketahui, bukan identitas node |
| `state` | Status operasional node |
| `version` | Versi protokol/perangkat lunak node |
| `next` | Pointer ke node berikutnya dalam linked list |

Kapasitas registry awal adalah 10 node. `count` menyatakan jumlah node yang sedang tersimpan.

## Interface monitor

Modul `interface.c` menggunakan `getifaddrs()` untuk membaca alamat IPv4 dan IPv6 yang sudah terpasang pada interface lokal. Satu record mewakili satu alamat pada satu interface. Modul menyimpan nama interface, alamat, netmask, prefix length, dan flag UP/RUNNING/LOOPBACK.

Informasi ini bersifat observasi lokal. Interface yang berstatus UP tidak otomatis berarti konektivitas internet tersedia. Pemeriksaan konektivitas dan heartbeat merupakan tahap terpisah.

## Batas keamanan dan cakupan

Registry dan interface monitor hanya membaca data lokal. Keduanya tidak memindai subnet, mengumpulkan host tetangga, atau membuka koneksi ke perangkat lain. Keberadaan alamat IP dalam registry tidak membuktikan bahwa node telah terautentikasi.
