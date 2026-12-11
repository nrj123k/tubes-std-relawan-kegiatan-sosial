# Sistem Manajemen Kegiatan Relawan Sosial (TUBES STD — Topik 6)

Aplikasi berbasis console (C++) yang mengimplementasikan **Multi Linked List Model MLL-01** (Relasi M-N dengan list relasi di dalam parent) dan **Binary Search Tree (BST)** secara rekursif tanpa library STL dan tanpa pernyataan `break`.

## Anggota Kelompok (`dikici` — Kelas IF-49-10)

| No | Nama Lengkap | NIM | Pembagian Tugas |
| :-: | :--- | :---: | :--- |
| 1 | Naufal Rofif Jauhari | 103012500363 | Perancangan & Implementasi ADT MLL-01 (`mll.h`, `mll.cpp`) |
| 2 | Melvin Ivander | 103012500143 | Perancangan & Implementasi ADT BST Rekursif (`bst.h`, `bst.cpp`) |
| 3 | Affan Mangi Layana | 103012500368 | Fungsionalitas Khusus Topik 6, Fitur Saran, & Menu Utama (`main.cpp`) |

## Struktur File

- `mll.h` & `mll.cpp`: Implementasi ADT Multi Linked List MLL-01 (`ListRelawan` parent dengan *insert first*, `ListKegiatan` child dengan *insert last*, `ElmRelasi` dengan *insert first*) beserta fitur khusus & fitur saran.
- `bst.h` & `bst.cpp`: Implementasi ADT Binary Search Tree (BST) rekursif untuk kalender kegiatan berdasarkan key tanggal (`YYYYMMDD`), mendukung key kembar ke subtree kanan dan *range search* dengan *pruning*.
- `main.cpp`: Antarmuka menu interaktif berbasis `while` tanpa `break`, validasi input, pemuat data dummy awal, dan pembersihan memori dinamis.
- `Laporan_Tubes_Tahap2_Kelompok_dikici.pdf`: Laporan Final Tugas Besar Tahap 2.

## Fitur Utama

1. **Manajemen Data Master (MLL-01 & BST)**: Tambah/hapus relawan, tambah/batalkan kegiatan (sinkronisasi otomatis MLL dan BST).
2. **Pendaftaran Relawan dengan Validasi**: Validasi kuota kebutuhan relawan dan pencegahan bentrok jadwal pada tanggal yang sama.
3. **Pencarian Rentang Tanggal (BST)**: Traversal *in-order* rekursif dengan pemangkasan cabang (*pruning*) beserta jumlah relawan terdaftar.
4. **Laporan Kekurangan Relawan & Rekomendasi**: Menampilkan kegiatan yang belum memenuhi kuota beserta rekomendasi relawan berkeahlian sesuai yang belum terdaftar dan bebas bentrok jadwal.
5. **Laporan Relawan Jam Kontribusi Terbanyak**: Menghitung akumulasi jam kontribusi tiap relawan dan menampilkan peraih tertinggi.
6. **Fitur Saran (Opsional)**:
   - Cetak sertifikat apresiasi relawan berdasarkan batas jam kontribusi minimal.
   - Pembatalan kegiatan beserta pemberitahuan (notifikasi) ke seluruh relawan terdaftar.
   - Rekap jumlah kegiatan sosial per lokasi.

## Cara Kompilasi & Menjalankan

```bash
g++ -Wall -Wextra -std=c++17 main.cpp mll.cpp bst.cpp -o tubes_relawan.exe
./tubes_relawan.exe
```
