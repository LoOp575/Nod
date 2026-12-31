# Nod: arsitektur tahap awal

## Model

Nod dirancang sebagai jaringan node terdistribusi dengan pola **hybrid**:
- Central controller mengelola registrasi, status, dan kebijakan.
- Node agent melaporkan status kepada controller.
- Komunikasi antarnode hanya diizinkan berdasarkan kebijakan.
- Koneksi lintas jaringan dirancang menggunakan koneksi terautentikasi, bukan mekanisme untuk melewati kontrol jaringan.

## Tahap implementasi

1. **Data model**: identitas, status, versi, dan registry lokal.
2. **Local node**: proses node tunggal dengan konfigurasi lokal.
3. **Local controller**: controller mengelola beberapa node dalam satu lingkungan uji.
4. **Multi-node**: beberapa proses node terhubung ke controller.
5. **Cross-network**: koneksi terenkripsi dan autentikasi node.
6. **Hybrid communication**: komunikasi antarnode dengan izin controller.

## Data node saat ini

| Field | Makna |
|---|---|
| `id` | Identitas logis node, unik dalam registry |
| `name` | Nama yang dapat dibaca manusia |
| `ip` | Alamat jaringan yang diketahui, bukan identitas node |
| `state` | Status operasional node |
| `version` | Versi protokol/perangkat lunak node |
| `next` | Pointer ke node berikutnya dalam linked list |

Kapasitas registry awal adalah 10 node. `count` menyatakan jumlah node yang sedang tersimpan; kapasitas adalah batas maksimum, bukan jumlah node aktif.

## Batas keamanan dan cakupan

Registry saat ini hanya menyimpan data lokal. Keberadaan alamat IP atau data node di registry tidak membuktikan bahwa node telah terautentikasi. Autentikasi, otorisasi, transport TLS, heartbeat, dan pengukuran konektivitas akan dirancang serta diuji sebagai tahap terpisah.

Tidak ada pemindaian jaringan atau koneksi jarak jauh pada fondasi ini.
