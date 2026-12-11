#include "mll.h"
#include "bst.h"

// ==================== PROSEDUR BANTU INPUT ====================
void bersihkanBufferInput() {
    if (cin.fail()) {
        cin.clear();
    }
    string sisaBaris;
    getline(cin, sisaBaris);
}

bool validasiFormatTanggal(int tanggal) {
    bool valid = false;
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;

    if (tahun >= 1900 && tahun <= 2100 && bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= 31) {
        valid = true;
    }
    return valid;
}

// ==================== PROSEDUR TAMBAH KEGIATAN TERINTEGRASI (MLL + BST) ====================
bool tambahKegiatanTerintegrasi(ListKegiatan &LK, adrBST &rootBST, Kegiatan dataBaru) {
    bool sukses = false;
    if (findKegiatan(LK, dataBaru.kodeKegiatan) != nullptr) {
        cout << "[GAGAL] Kode kegiatan '" << dataBaru.kodeKegiatan << "' sudah terdaftar.\n";
    } else if (!validasiFormatTanggal(dataBaru.tanggal)) {
        cout << "[GAGAL] Format tanggal tidak valid. Gunakan format YYYYMMDD (contoh: 20261115).\n";
    } else if (dataBaru.kebutuhanRelawan <= 0) {
        cout << "[GAGAL] Kebutuhan relawan harus lebih dari 0.\n";
    } else {
        adrChild nodeChild = allocateKegiatan(dataBaru);
        insertLastKegiatan(LK, nodeChild);

        adrBST nodeKalender = allocateNodeBST(dataBaru.tanggal, nodeChild);
        insertBST(rootBST, nodeKalender);
        sukses = true;
    }
    return sukses;
}

// ==================== DATA AWAL (DUMMY) UNTUK PENGUJIAN ====================
void muatDataDummy(ListRelawan &LR, ListKegiatan &LK, adrBST &rootBST) {
    // 1. Tambah 5 Data Relawan (Parent - Insert First)
    Relawan r1 = {"REL-01", "Budi Santoso", "Bandung", "Medis"};
    Relawan r2 = {"REL-02", "Siti Rahma", "Jakarta", "Logistik"};
    Relawan r3 = {"REL-03", "Andi Wijaya", "Bandung", "Edukasi"};
    Relawan r4 = {"REL-04", "Dewi Lestari", "Garut", "Medis"};
    Relawan r5 = {"REL-05", "Raka Pratama", "Cimahi", "Logistik"};

    insertFirstRelawan(LR, allocateRelawan(r1));
    insertFirstRelawan(LR, allocateRelawan(r2));
    insertFirstRelawan(LR, allocateRelawan(r3));
    insertFirstRelawan(LR, allocateRelawan(r4));
    insertFirstRelawan(LR, allocateRelawan(r5));

    // 2. Tambah 6 Data Kegiatan Sosial (Child - Insert Last + BST Kalender)
    // KEG-03 dan KEG-06 sengaja bertanggal sama (20261125) untuk menguji key kembar BST & validasi bentrok
    Kegiatan k1 = {"KEG-02", "Tanam Pohon Citarum", "Bandung", 20261115, 3};
    Kegiatan k2 = {"KEG-01", "Baksos Desa Sukamaju", "Garut", 20261105, 2};
    Kegiatan k3 = {"KEG-03", "Donor Darah Kampus", "Bandung", 20261125, 3};
    Kegiatan k4 = {"KEG-04", "Posko Kesehatan Gratis", "Cimahi", 20261110, 2};
    Kegiatan k5 = {"KEG-05", "Bagi Sembako Panti", "Jakarta", 20261120, 4};
    Kegiatan k6 = {"KEG-06", "Kelas Literasi Anak", "Garut", 20261125, 2};

    tambahKegiatanTerintegrasi(LK, rootBST, k1);
    tambahKegiatanTerintegrasi(LK, rootBST, k2);
    tambahKegiatanTerintegrasi(LK, rootBST, k3);
    tambahKegiatanTerintegrasi(LK, rootBST, k4);
    tambahKegiatanTerintegrasi(LK, rootBST, k5);
    tambahKegiatanTerintegrasi(LK, rootBST, k6);

    // 3. Daftarkan beberapa relasi partisipasi awal
    daftarRelawanKeKegiatan(LR, LK, "REL-01", "KEG-01", "Tim Medis", 6);
    daftarRelawanKeKegiatan(LR, LK, "REL-01", "KEG-02", "Anggota Lapangan", 4);
    daftarRelawanKeKegiatan(LR, LK, "REL-01", "KEG-03", "Koordinator Medis", 5);
    daftarRelawanKeKegiatan(LR, LK, "REL-02", "KEG-02", "Koordinator Logistik", 5);
    daftarRelawanKeKegiatan(LR, LK, "REL-02", "KEG-05", "Logistik", 6);
    daftarRelawanKeKegiatan(LR, LK, "REL-03", "KEG-06", "Pengajar", 4);
    daftarRelawanKeKegiatan(LR, LK, "REL-04", "KEG-01", "Perawat", 6);
}

// ==================== PEMBERSIHAN MEMORI SAAT KELUAR ====================
void bersihkanSemuaMemori(ListRelawan &LR, ListKegiatan &LK, adrBST &rootBST) {
    deleteAllBST(rootBST);

    adrParent P = LR.first;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            adrRelasi hapusR = R;
            R = R->next;
            delete hapusR;
        }
        adrParent hapusP = P;
        P = P->next;
        delete hapusP;
    }
    LR.first = nullptr;

    adrChild C = LK.first;
    while (C != nullptr) {
        adrChild hapusC = C;
        C = C->next;
        delete hapusC;
    }
    LK.first = nullptr;
    LK.last = nullptr;
}

// ==================== TAMPILAN MENU UTAMA ====================
void tampilkanMenuUtama() {
    cout << "\n==========================================================\n";
    cout << "          SISTEM MANAJEMEN KEGIATAN RELAWAN SOSIAL        \n";
    cout << "        (Multi Linked List MLL-01 & Binary Search Tree)   \n";
    cout << "==========================================================\n";
    cout << "1. Tambah Data Relawan\n";
    cout << "2. Tambah Data Kegiatan Sosial\n";
    cout << "3. Daftarkan Relawan ke Kegiatan\n";
    cout << "4. Cari Kegiatan Berdasarkan Rentang Tanggal (BST)\n";
    cout << "5. Laporan Kegiatan Kekurangan Relawan & Rekomendasi\n";
    cout << "6. Laporan Relawan dengan Total Jam Kontribusi Terbanyak\n";
    cout << "7. Tampilkan Semua Relawan & Kegiatan (MLL)\n";
    cout << "8. Tampilkan Kalender Kegiatan & Statistik Pohon (BST)\n";
    cout << "9. Hapus Partisipasi / Hapus Relawan / Batalkan Kegiatan\n";
    cout << "10. Fitur Tambahan (Sertifikat Relawan & Rekap per Lokasi)\n";
    cout << "0. Keluar\n";
    cout << "----------------------------------------------------------\n";
    cout << "Masukkan pilihan menu: ";
}

// ==================== PROGRAM UTAMA ====================
int main() {
    // Deklarasi variabel utama struktur data
    ListRelawan LR;
    ListKegiatan LK;
    adrBST rootBST;

    createListRelawan(LR);
    createListKegiatan(LK);
    createBST(rootBST);

    // Muat data dummy awal agar aplikasi siap langsung diuji
    cout << "Memuat data awal (dummy) kegiatan relawan sosial...\n";
    muatDataDummy(LR, LK, rootBST);

    int pilihan = -1;
    bool selesai = false;

    while (!selesai) {
        tampilkanMenuUtama();
        if (!(cin >> pilihan)) {
            bersihkanBufferInput();
            cout << "[PERINGATAN] Input harus berupa angka menu (0-10).\n";
            pilihan = -1;
        } else {
            bersihkanBufferInput();

            if (pilihan == 1) {
                Relawan dataBaru;
                cout << "\n--- TAMBAH DATA RELAWAN (INSERT FIRST) ---\n";
                cout << "ID Relawan (contoh: REL-06): ";
                getline(cin, dataBaru.idRelawan);
                if (findRelawan(LR, dataBaru.idRelawan) != nullptr) {
                    cout << "[GAGAL] ID Relawan '" << dataBaru.idRelawan << "' sudah terdaftar.\n";
                } else {
                    cout << "Nama Lengkap               : ";
                    getline(cin, dataBaru.nama);
                    cout << "Domisili                   : ";
                    getline(cin, dataBaru.domisili);
                    cout << "Keahlian                   : ";
                    getline(cin, dataBaru.keahlian);

                    adrParent nodeRelawan = allocateRelawan(dataBaru);
                    insertFirstRelawan(LR, nodeRelawan);
                    cout << "[BERHASIL] Relawan '" << dataBaru.nama << "' berhasil ditambahkan.\n";
                }
            } else if (pilihan == 2) {
                Kegiatan dataBaru;
                cout << "\n--- TAMBAH DATA KEGIATAN SOSIAL (INSERT LAST + BST) ---\n";
                cout << "Kode Kegiatan (contoh: KEG-07): ";
                getline(cin, dataBaru.kodeKegiatan);
                cout << "Nama Kegiatan                 : ";
                getline(cin, dataBaru.namaKegiatan);
                cout << "Lokasi                        : ";
                getline(cin, dataBaru.lokasi);
                cout << "Tanggal (Format YYYYMMDD)     : ";
                cin >> dataBaru.tanggal;
                cout << "Kebutuhan Jumlah Relawan      : ";
                cin >> dataBaru.kebutuhanRelawan;
                bersihkanBufferInput();

                if (tambahKegiatanTerintegrasi(LK, rootBST, dataBaru)) {
                    cout << "[BERHASIL] Kegiatan '" << dataBaru.namaKegiatan
                         << "' berhasil ditambahkan ke MLL dan BST Kalender.\n";
                }
            } else if (pilihan == 3) {
                string idRel, kodeKeg, peran;
                int jam = 0;
                cout << "\n--- DAFTARKAN RELAWAN KE KEGIATAN ---\n";
                cout << "ID Relawan      : ";
                getline(cin, idRel);
                cout << "Kode Kegiatan   : ";
                getline(cin, kodeKeg);
                cout << "Peran Relawan   : ";
                getline(cin, peran);
                cout << "Jam Kontribusi  : ";
                cin >> jam;
                bersihkanBufferInput();

                daftarRelawanKeKegiatan(LR, LK, idRel, kodeKeg, peran, jam);
            } else if (pilihan == 4) {
                int tglAwal = 0;
                int tglAkhir = 0;
                cout << "\n--- CARI KEGIATAN RENTANG TANGGAL (BST) ---\n";
                cout << "Tanggal Awal  (YYYYMMDD): ";
                cin >> tglAwal;
                cout << "Tanggal Akhir (YYYYMMDD): ";
                cin >> tglAkhir;
                bersihkanBufferInput();

                if (!validasiFormatTanggal(tglAwal) || !validasiFormatTanggal(tglAkhir)) {
                    cout << "[GAGAL] Format tanggal tidak valid. Gunakan YYYYMMDD.\n";
                } else if (tglAwal > tglAkhir) {
                    cout << "[GAGAL] Tanggal awal tidak boleh lebih besar dari tanggal akhir.\n";
                } else {
                    int jumlahKetemu = 0;
                    cout << "\nKegiatan pada rentang " << formatTanggal(tglAwal)
                         << " s.d. " << formatTanggal(tglAkhir) << ":\n";
                    tampilKegiatanRentangTanggal(rootBST, LR, tglAwal, tglAkhir, jumlahKetemu);
                    if (jumlahKetemu == 0) {
                        cout << "  Tidak ada kegiatan pada rentang tanggal tersebut.\n";
                    } else {
                        cout << "Total ditemukan: " << jumlahKetemu << " kegiatan.\n";
                    }
                }
            } else if (pilihan == 5) {
                string keahlianFilter;
                cout << "\nMasukkan keahlian yang dicari (kosongkan/Enter untuk semua keahlian): ";
                getline(cin, keahlianFilter);
                tampilKegiatanKurangDanRekomendasi(LR, LK, keahlianFilter);
            } else if (pilihan == 6) {
                tampilRelawanJamTerbanyak(LR);
            } else if (pilihan == 7) {
                showAllData(LR, LK);
            } else if (pilihan == 8) {
                cout << "\n=== KALENDER KEGIATAN SOSIAL (BST TRAVERSAL) ===\n";
                if (rootBST == nullptr) {
                    cout << "Kalender BST masih kosong.\n";
                } else {
                    cout << "\n[In-Order - Urut Kronologis Tanggal]:\n";
                    inOrder(rootBST, LR);

                    cout << "\n[Pre-Order]:\n";
                    preOrder(rootBST);
                    cout << "\n";

                    cout << "\n[Post-Order]:\n";
                    postOrder(rootBST);
                    cout << "\n";

                    statBST(rootBST);
                }
            } else if (pilihan == 9) {
                int subPilihan = 0;
                cout << "\n--- MENU PENGHAPUSAN & PEMBATALAN ---\n";
                cout << "1. Hapus Partisipasi (Relasi Relawan - Kegiatan)\n";
                cout << "2. Hapus Data Relawan (beserta seluruh relasinya)\n";
                cout << "3. Batalkan / Hapus Kegiatan (Notifikasi + Hapus MLL & BST)\n";
                cout << "Pilih aksi (1-3): ";
                cin >> subPilihan;
                bersihkanBufferInput();

                if (subPilihan == 1) {
                    string idRel, kodeKeg;
                    cout << "ID Relawan    : ";
                    getline(cin, idRel);
                    cout << "Kode Kegiatan : ";
                    getline(cin, kodeKeg);

                    adrParent P = findRelawan(LR, idRel);
                    adrChild C = findKegiatan(LK, kodeKeg);
                    bool berhasil = false;
                    deleteRelasi(P, C, berhasil);
                    if (berhasil) {
                        cout << "[BERHASIL] Partisipasi relawan telah dihapus.\n";
                    } else {
                        cout << "[GAGAL] Relasi tidak ditemukan.\n";
                    }
                } else if (subPilihan == 2) {
                    string idRel;
                    cout << "ID Relawan yang dihapus: ";
                    getline(cin, idRel);

                    bool berhasil = false;
                    deleteRelawan(LR, idRel, berhasil);
                    if (berhasil) {
                        cout << "[BERHASIL] Relawan '" << idRel << "' beserta relasinya telah dihapus.\n";
                    } else {
                        cout << "[GAGAL] Relawan '" << idRel << "' tidak ditemukan.\n";
                    }
                } else if (subPilihan == 3) {
                    string kodeKeg;
                    cout << "Kode Kegiatan yang dibatalkan/dihapus: ";
                    getline(cin, kodeKeg);

                    adrChild target = findKegiatan(LK, kodeKeg);
                    if (target == nullptr) {
                        cout << "[GAGAL] Kegiatan '" << kodeKeg << "' tidak ditemukan.\n";
                    } else {
                        // Tampilkan pemberitahuan pembatalan ke seluruh relawan terdaftar
                        notifikasiPembatalanKegiatan(LR, target);

                        int tglTarget = target->info.tanggal;
                        adrChild deletedChild = nullptr;
                        bool berhasilMLL = false;
                        bool berhasilBST = false;

                        deleteKegiatan(LR, LK, kodeKeg, deletedChild, berhasilMLL);
                        if (berhasilMLL && deletedChild != nullptr) {
                            deleteBST(rootBST, tglTarget, deletedChild, berhasilBST);
                            delete deletedChild;
                            cout << "[BERHASIL] Kegiatan '" << kodeKeg
                                 << "' telah dihapus dari MLL dan BST Kalender.\n";
                        }
                    }
                } else {
                    cout << "[PERINGATAN] Sub-pilihan tidak valid.\n";
                }
            } else if (pilihan == 10) {
                int subPilihan = 0;
                cout << "\n--- FITUR TAMBAHAN (SARAN) ---\n";
                cout << "1. Cetak Sertifikat Relawan (berdasarkan batas jam minimal)\n";
                cout << "2. Rekap Jumlah Kegiatan per Lokasi\n";
                cout << "3. Cari Semua Kegiatan pada Tanggal Tertentu (BST)\n";
                cout << "Pilih aksi (1-3): ";
                cin >> subPilihan;
                bersihkanBufferInput();

                if (subPilihan == 1) {
                    int batasJam = 0;
                    cout << "Masukkan batas minimal jam kontribusi: ";
                    cin >> batasJam;
                    bersihkanBufferInput();
                    cetakSertifikatRelawan(LR, batasJam);
                } else if (subPilihan == 2) {
                    rekapKegiatanPerLokasi(LK);
                } else if (subPilihan == 3) {
                    int tglCari = 0;
                    cout << "Masukkan tanggal yang dicari (YYYYMMDD): ";
                    cin >> tglCari;
                    bersihkanBufferInput();
                    int jumlahKetemu = 0;
                    cout << "\nHasil pencarian kegiatan pada " << formatTanggal(tglCari) << ":\n";
                    searchSemuaTanggalBST(rootBST, LR, tglCari, jumlahKetemu);
                    if (jumlahKetemu == 0) {
                        cout << "  Tidak ada kegiatan pada tanggal tersebut.\n";
                    }
                } else {
                    cout << "[PERINGATAN] Sub-pilihan tidak valid.\n";
                }
            } else if (pilihan == 0) {
                selesai = true;
                cout << "\nTerima kasih telah menggunakan Sistem Manajemen Kegiatan Relawan Sosial.\n";
            } else {
                cout << "[PERINGATAN] Pilihan menu tidak dikenali. Silakan pilih 0-10.\n";
            }
        }
    }

    bersihkanSemuaMemori(LR, LK, rootBST);
    return 0;
}
