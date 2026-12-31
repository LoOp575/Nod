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
3. **Protocol and transport foundation**: header pesan berversi dan pembacaan frame TCP dengan batas ukuran.
4. **Local node**: proses node tunggal dengan konfigurasi lokal.
5. **Local controller**: controller mengelola beberapa node dalam satu lingkungan uji.
6. **Authentication and encryption**: identitas node dan kanal komunikasi terlindungi.
7. **Multi-node and hybrid communication**: beberapa node terhubung ke controller dan berkomunikasi sesuai kebijakan.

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

Informasi ini bersifat observasi lokal. Interface yang berstatus UP tidak otomatis berarti konektivitas internet tersedia.

## Protocol and TCP transport

Modul `protocol.c` menyerialisasi header Nod 12-byte secara eksplisit dalam network byte order. Header berisi magic, versi protokol, tipe pesan, dan panjang payload. Tipe pesan awal dibatasi pada HELLO, HEARTBEAT, dan STATUS; payload dibatasi maksimal 4096 byte.

Modul `transport.c` menyediakan koneksi TCP outbound dan fungsi pengiriman/penerimaan frame yang menangani partial read/write serta interupsi sistem call. Transport hanya memindahkan frame protokol; tidak ada penerjemah perintah, eksekusi shell, atau penulisan payload ke file.

Fitur ini belum menyediakan autentikasi, enkripsi, timeout koneksi, server controller, maupun kebijakan heartbeat. Karena itu, ini merupakan fondasi protokol untuk pengembangan dan pengujian lokal, bukan kanal aman untuk jaringan publik.

## Batas keamanan dan cakupan

Registry dan interface monitor hanya membaca data lokal. Keduanya tidak memindai subnet atau mengumpulkan host tetangga. Keberadaan alamat IP dalam registry tidak membuktikan bahwa node telah terautentikasi.
