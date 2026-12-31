# Nod: arsitektur tahap awal

## Model

Nod dirancang sebagai jaringan node terdistribusi dengan pola **hybrid**:
- Central controller mengelola registrasi, status, dan kebijakan.
- Node agent melaporkan status kepada controller.
- Komunikasi antarnode hanya diizinkan berdasarkan kebijakan.
- Koneksi lintas jaringan nantinya menggunakan autentikasi dan enkripsi.

## Tahap implementasi

1. **Data model**: identitas, status, dan registry lokal.
2. **Local interface monitor**: membaca alamat dan status interface milik mesin sendiri.
3. **Protocol and transport**: header pesan berversi, payload terbatas, dan loop TCP yang menangani partial read/write.
4. **Local controller experiment**: listener TCP loopback untuk menguji alur socket, bind, listen, accept, dan pertukaran frame.
5. **Authentication and encryption**: identitas node dan kanal komunikasi terlindungi.
6. **Multi-node and hybrid communication**: beberapa node terhubung ke controller dan berkomunikasi sesuai kebijakan.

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

Modul `protocol.c` menyerialisasi header Nod 12-byte dalam network byte order. Header berisi magic, versi protokol, tipe pesan, dan panjang payload. Tipe pesan awal dibatasi pada HELLO, HEARTBEAT, dan STATUS; payload dibatasi maksimal 4096 byte.

Modul `transport.c` menyediakan koneksi TCP outbound serta pengiriman/penerimaan frame yang menangani partial read/write dan interupsi system call.

Modul `listener.c` menambahkan alur server TCP untuk eksperimen lokal:
- Membuat socket IPv4.
- Bind hanya ke 127.0.0.1.
- Memanggil listen dengan backlog yang ditentukan.
- Menerima satu koneksi melalui accept.

Setelah koneksi diterima, aplikasi dapat membaca satu frame Nod menggunakan `nod_frame_receive()`. Pengujian membuat client dan listener lokal, lalu bertukar pesan HELLO.

## Batas keamanan dan cakupan

Listener ini sengaja hanya terikat ke loopback. Belum ada autentikasi, enkripsi, timeout, retry, atau kebijakan heartbeat. Jangan menganggap koneksi TCP sebagai identitas node yang tepercaya.

Frame yang diterima hanya diperlakukan sebagai data protokol dengan tipe dan panjang yang tervalidasi. Tidak ada eksekusi shell, penerjemah perintah, atau mekanisme penulisan dan eksekusi file jarak jauh. Modul ini merupakan fondasi pengujian socket dan protokol.
