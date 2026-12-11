// =====================================================================
// SISTEM MANAJEMEN KEGIATAN RELAWAN SOSIAL (TOPIK 6 - KELOMPOK DIKICI)
// Versi Single-File Lengkap (MLL-01 + BST Rekursif + Main)
// Tanpa STL, Tanpa break, Tanpa return di dalam perulangan
// =====================================================================


#include <iostream>
#include <string>

using namespace std;

// ==================== TIPE DATA BENTUKAN (MLL-01) ====================
struct Relawan {
    string idRelawan;
    string nama;
    string domisili;
    string keahlian;
};

struct Kegiatan {
    string kodeKegiatan;
    string namaKegiatan;
    string lokasi;
    int tanggal;          // Format YYYYMMDD (contoh: 20261115)
    int kebutuhanRelawan; // Kuota maksimal relawan
};

typedef struct ElmRelawan *adrParent;
typedef struct ElmKegiatan *adrChild;
typedef struct ElmRelasi *adrRelasi;

// Node Child (List Kegiatan - warna kuning pada diagram MLL-01)
struct ElmKegiatan {
    Kegiatan info;
    adrChild next;
};

// Node Relasi (List Relasi di dalam Parent - warna hijau pada diagram MLL-01)
struct ElmRelasi {
    string peran;
    int jamKontribusi;
    adrChild ptrKegiatan;
    adrRelasi next;
};

// Node Parent (List Relawan - warna biru pada diagram MLL-01)
struct ElmRelawan {
    Relawan info;
    adrRelasi firstRelasi;
    adrParent next;
};

struct ListRelawan {
    adrParent first;
};

struct ListKegiatan {
    adrChild first;
    adrChild last;
};

// ==================== INISIALISASI & ALOKASI ====================
void createListRelawan(ListRelawan &LR);
void createListKegiatan(ListKegiatan &LK);

adrParent allocateRelawan(Relawan data);
adrChild allocateKegiatan(Kegiatan data);
adrRelasi allocateRelasi(string peran, int jamKontribusi, adrChild ptrKegiatan);

// ==================== OPERASI DASAR MLL-01 ====================
// Parent menggunakan Insert First, Child menggunakan Insert Last, Relasi menggunakan Insert First
void insertFirstRelawan(ListRelawan &LR, adrParent P);
void insertLastKegiatan(ListKegiatan &LK, adrChild C);
void insertFirstRelasi(adrParent &P, adrRelasi R);

// Pencarian & Pemeriksaan
adrParent findRelawan(ListRelawan LR, string idRelawan);
adrChild findKegiatan(ListKegiatan LK, string kodeKegiatan);
bool isBerelasi(adrParent P, adrChild C);
bool hasJadwalBentrok(adrParent P, int tanggal);

// Penghapusan
void deleteRelasi(adrParent &P, adrChild C, bool &berhasil);
void deleteRelawan(ListRelawan &LR, string idRelawan, bool &berhasil);
void deleteKegiatan(ListRelawan &LR, ListKegiatan &LK, string kodeKegiatan, adrChild &deletedChild, bool &berhasil);

// Perhitungan & Tampilan Dasar
int countRelawanKegiatan(ListRelawan LR, adrChild C);
int hitungTotalJamRelawan(adrParent P);
void showAllRelawan(ListRelawan LR);
void showAllKegiatan(ListRelawan LR, ListKegiatan LK);
void showAllData(ListRelawan LR, ListKegiatan LK);

// ==================== FUNGSIONALITAS KHUSUS TOPIK 6 ====================
// Khusus 1: Pendaftaran relawan dengan validasi kuota & bentrok tanggal
bool daftarRelawanKeKegiatan(ListRelawan &LR, ListKegiatan LK, string idRelawan, string kodeKegiatan, string peran, int jamKontribusi);

// Khusus 3: Kegiatan kekurangan relawan + rekomendasi relawan berkeahlian sesuai
void tampilKegiatanKurangDanRekomendasi(ListRelawan LR, ListKegiatan LK, string keahlianDicari);

// Khusus 4: Relawan dengan total jam kontribusi terbanyak
void tampilRelawanJamTerbanyak(ListRelawan LR);

// ==================== FUNGSIONALITAS SARAN (OPSIONAL) ====================
// Saran 1: Sertifikat sederhana untuk relawan dengan total jam >= batasJam
void cetakSertifikatRelawan(ListRelawan LR, int batasJam);

// Saran 2: Pembatalan kegiatan beserta pemberitahuan ke relawan terdaftar
void notifikasiPembatalanKegiatan(ListRelawan LR, adrChild C);

// Saran 3: Rekap jumlah kegiatan sosial per lokasi
void rekapKegiatanPerLokasi(ListKegiatan LK);

// Utilitas format tanggal YYYYMMDD -> DD-MM-YYYY
string formatTanggal(int tanggal);




// ==================== TIPE DATA BENTUKAN (BST KALENDER) ====================
typedef struct NodeBST *adrBST;

struct NodeBST {
    int tanggal;          // Key BST (Format YYYYMMDD)
    adrChild ptrKegiatan; // Pointer menuju node Kegiatan (Child) pada MLL-01
    adrBST left;
    adrBST right;
};

// ==================== INISIALISASI & ALOKASI ====================
void createBST(adrBST &root);
adrBST allocateNodeBST(int tanggal, adrChild ptrKegiatan);

// ==================== OPERASI DASAR BST (REKURSIF) ====================
// Key kembar (tanggal >= root->tanggal) disisipkan ke subtree kanan
void insertBST(adrBST &root, adrBST nodeBaru);

// Mencari node pertama dengan tanggal tertentu (rekursif)
adrBST searchBST(adrBST root, int tanggal);

// Menampilkan semua kegiatan pada tanggal persis tertentu (rekursif, mendukung key kembar)
void searchSemuaTanggalBST(adrBST root, ListRelawan LR, int tanggal, int &jumlahDitemukan);

// Menghapus node BST berdasarkan tanggal & ptrKegiatan (rekursif: daun, 1 anak, 2 anak)
void deleteBST(adrBST &root, int tanggal, adrChild targetChild, bool &berhasil);

// Traversal Rekursif
void inOrder(adrBST root, ListRelawan LR);
void preOrder(adrBST root);
void postOrder(adrBST root);

// Statistik Pohon BST (Rekursif)
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
int heightBST(adrBST root);
int countNodeBST(adrBST root);
void statBST(adrBST root);

// ==================== FUNGSIONALITAS KHUSUS 2 (BST) ====================
// Menampilkan seluruh kegiatan pada rentang [tglAwal .. tglAkhir] secara terurut (In-Order + Pruning)
void tampilKegiatanRentangTanggal(adrBST root, ListRelawan LR, int tglAwal, int tglAkhir, int &jumlahDitemukan);

// Pembersihan memori BST secara rekursif
void deleteAllBST(adrBST &root);



// ==================== UTILITAS INTERNAL ====================
string toLowerStr(string s) {
    string hasil = s;
    int i = 0;
    int panjang = (int)hasil.length();
    while (i < panjang) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = hasil[i] + ('a' - 'A');
        }
        i = i + 1;
    }
    return hasil;
}

string formatTanggal(int tanggal) {
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;

    string strHari = to_string(hari);
    if (hari < 10) {
        strHari = "0" + strHari;
    }
    string strBulan = to_string(bulan);
    if (bulan < 10) {
        strBulan = "0" + strBulan;
    }
    string strTahun = to_string(tahun);

    return strHari + "-" + strBulan + "-" + strTahun;
}

// ==================== INISIALISASI & ALOKASI ====================
void createListRelawan(ListRelawan &LR) {
    LR.first = nullptr;
}

void createListKegiatan(ListKegiatan &LK) {
    LK.first = nullptr;
    LK.last = nullptr;
}

adrParent allocateRelawan(Relawan data) {
    adrParent P = new ElmRelawan;
    P->info = data;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

adrChild allocateKegiatan(Kegiatan data) {
    adrChild C = new ElmKegiatan;
    C->info = data;
    C->next = nullptr;
    return C;
}

adrRelasi allocateRelasi(string peran, int jamKontribusi, adrChild ptrKegiatan) {
    adrRelasi R = new ElmRelasi;
    R->peran = peran;
    R->jamKontribusi = jamKontribusi;
    R->ptrKegiatan = ptrKegiatan;
    R->next = nullptr;
    return R;
}

// ==================== OPERASI DASAR MLL-01 ====================
void insertFirstRelawan(ListRelawan &LR, adrParent P) {
    if (P != nullptr) {
        if (LR.first == nullptr) {
            LR.first = P;
        } else {
            P->next = LR.first;
            LR.first = P;
        }
    }
}

void insertLastKegiatan(ListKegiatan &LK, adrChild C) {
    if (C != nullptr) {
        if (LK.first == nullptr) {
            LK.first = C;
            LK.last = C;
        } else {
            LK.last->next = C;
            LK.last = C;
        }
    }
}

void insertFirstRelasi(adrParent &P, adrRelasi R) {
    if (P != nullptr && R != nullptr) {
        if (P->firstRelasi == nullptr) {
            P->firstRelasi = R;
        } else {
            R->next = P->firstRelasi;
            P->firstRelasi = R;
        }
    }
}

adrParent findRelawan(ListRelawan LR, string idRelawan) {
    adrParent P = LR.first;
    adrParent hasil = nullptr;
    bool ditemukan = false;

    while (P != nullptr && !ditemukan) {
        if (P->info.idRelawan == idRelawan) {
            hasil = P;
            ditemukan = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

adrChild findKegiatan(ListKegiatan LK, string kodeKegiatan) {
    adrChild C = LK.first;
    adrChild hasil = nullptr;
    bool ditemukan = false;

    while (C != nullptr && !ditemukan) {
        if (C->info.kodeKegiatan == kodeKegiatan) {
            hasil = C;
            ditemukan = true;
        } else {
            C = C->next;
        }
    }
    return hasil;
}

bool isBerelasi(adrParent P, adrChild C) {
    bool ketemu = false;
    if (P != nullptr && C != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr && !ketemu) {
            if (R->ptrKegiatan == C) {
                ketemu = true;
            } else {
                R = R->next;
            }
        }
    }
    return ketemu;
}

bool hasJadwalBentrok(adrParent P, int tanggal) {
    bool bentrok = false;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr && !bentrok) {
            if (R->ptrKegiatan != nullptr && R->ptrKegiatan->info.tanggal == tanggal) {
                bentrok = true;
            } else {
                R = R->next;
            }
        }
    }
    return bentrok;
}

void deleteRelasi(adrParent &P, adrChild C, bool &berhasil) {
    berhasil = false;
    if (P != nullptr && C != nullptr && P->firstRelasi != nullptr) {
        adrRelasi R = P->firstRelasi;
        adrRelasi prev = nullptr;
        bool ditemukan = false;

        while (R != nullptr && !ditemukan) {
            if (R->ptrKegiatan == C) {
                ditemukan = true;
            } else {
                prev = R;
                R = R->next;
            }
        }

        if (ditemukan) {
            if (prev == nullptr) {
                P->firstRelasi = R->next;
            } else {
                prev->next = R->next;
            }
            R->next = nullptr;
            R->ptrKegiatan = nullptr;
            delete R;
            berhasil = true;
        }
    }
}

void deleteRelawan(ListRelawan &LR, string idRelawan, bool &berhasil) {
    berhasil = false;
    adrParent P = LR.first;
    adrParent prev = nullptr;
    bool ditemukan = false;

    while (P != nullptr && !ditemukan) {
        if (P->info.idRelawan == idRelawan) {
            ditemukan = true;
        } else {
            prev = P;
            P = P->next;
        }
    }

    if (ditemukan) {
        // Hapus seluruh node relasi milik parent terlebih dahulu
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            adrRelasi hapusR = R;
            R = R->next;
            hapusR->next = nullptr;
            hapusR->ptrKegiatan = nullptr;
            delete hapusR;
        }
        P->firstRelasi = nullptr;

        if (prev == nullptr) {
            LR.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
        delete P;
        berhasil = true;
    }
}

void deleteKegiatan(ListRelawan &LR, ListKegiatan &LK, string kodeKegiatan, adrChild &deletedChild, bool &berhasil) {
    berhasil = false;
    deletedChild = nullptr;

    adrChild C = LK.first;
    adrChild prev = nullptr;
    bool ditemukan = false;

    while (C != nullptr && !ditemukan) {
        if (C->info.kodeKegiatan == kodeKegiatan) {
            ditemukan = true;
        } else {
            prev = C;
            C = C->next;
        }
    }

    if (ditemukan) {
        // Hapus seluruh relasi dari semua parent yang menunjuk ke kegiatan ini
        adrParent P = LR.first;
        while (P != nullptr) {
            bool hapusRel = false;
            deleteRelasi(P, C, hapusRel);
            P = P->next;
        }

        // Lepas node C dari ListKegiatan (single linked list dengan first & last)
        if (C == LK.first && C == LK.last) {
            LK.first = nullptr;
            LK.last = nullptr;
        } else if (C == LK.first) {
            LK.first = C->next;
        } else if (C == LK.last) {
            prev->next = nullptr;
            LK.last = prev;
        } else {
            prev->next = C->next;
        }

        C->next = nullptr;
        deletedChild = C; // Dikembalikan agar caller dapat menghapus node BST terkait sebelum delete
        berhasil = true;
    }
}

int countRelawanKegiatan(ListRelawan LR, adrChild C) {
    int jumlah = 0;
    if (C != nullptr) {
        adrParent P = LR.first;
        while (P != nullptr) {
            if (isBerelasi(P, C)) {
                jumlah = jumlah + 1;
            }
            P = P->next;
        }
    }
    return jumlah;
}

int hitungTotalJamRelawan(adrParent P) {
    int totalJam = 0;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            totalJam = totalJam + R->jamKontribusi;
            R = R->next;
        }
    }
    return totalJam;
}

void showAllRelawan(ListRelawan LR) {
    cout << "\n--- DAFTAR RELAWAN & KEGIATAN YANG DIIKUTI (PARENT -> RELASI -> CHILD) ---\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        adrParent P = LR.first;
        int nomor = 1;
        while (P != nullptr) {
            int totalJam = hitungTotalJamRelawan(P);
            cout << nomor << ". [" << P->info.idRelawan << "] " << P->info.nama
                 << " | Domisili: " << P->info.domisili
                 << " | Keahlian: " << P->info.keahlian
                 << " | Total Jam: " << totalJam << " jam\n";

            adrRelasi R = P->firstRelasi;
            if (R == nullptr) {
                cout << "     -> Belum mengikuti kegiatan apapun.\n";
            } else {
                while (R != nullptr) {
                    if (R->ptrKegiatan != nullptr) {
                        cout << "     -> [" << R->ptrKegiatan->info.kodeKegiatan << "] "
                             << R->ptrKegiatan->info.namaKegiatan
                             << " (" << formatTanggal(R->ptrKegiatan->info.tanggal) << ")"
                             << " | Peran: " << R->peran
                             << " | Kontribusi: " << R->jamKontribusi << " jam\n";
                    }
                    R = R->next;
                }
            }
            P = P->next;
            nomor = nomor + 1;
        }
    }
}

void showAllKegiatan(ListRelawan LR, ListKegiatan LK) {
    cout << "\n--- DAFTAR KEGIATAN SOSIAL & PESERTA TERDAFTAR (LIST CHILD) ---\n";
    if (LK.first == nullptr) {
        cout << "Belum ada data kegiatan sosial.\n";
    } else {
        adrChild C = LK.first;
        int nomor = 1;
        while (C != nullptr) {
            int terdaftar = countRelawanKegiatan(LR, C);
            cout << nomor << ". [" << C->info.kodeKegiatan << "] " << C->info.namaKegiatan
                 << " | Lokasi: " << C->info.lokasi
                 << " | Tanggal: " << formatTanggal(C->info.tanggal)
                 << " (" << C->info.tanggal << ")"
                 << " | Kuota: " << terdaftar << "/" << C->info.kebutuhanRelawan << "\n";

            // Tampilkan daftar relawan yang terdaftar di kegiatan ini
            adrParent P = LR.first;
            bool adaPeserta = false;
            while (P != nullptr) {
                adrRelasi R = P->firstRelasi;
                bool ketemuDiParent = false;
                while (R != nullptr && !ketemuDiParent) {
                    if (R->ptrKegiatan == C) {
                        cout << "     * [" << P->info.idRelawan << "] " << P->info.nama
                             << " (" << P->info.keahlian << ") - Peran: " << R->peran
                             << ", " << R->jamKontribusi << " jam\n";
                        adaPeserta = true;
                        ketemuDiParent = true;
                    } else {
                        R = R->next;
                    }
                }
                P = P->next;
            }
            if (!adaPeserta) {
                cout << "     * Belum ada relawan terdaftar.\n";
            }

            C = C->next;
            nomor = nomor + 1;
        }
    }
}

void showAllData(ListRelawan LR, ListKegiatan LK) {
    showAllRelawan(LR);
    showAllKegiatan(LR, LK);
}

// ==================== FUNGSIONALITAS KHUSUS TOPIK 6 ====================
bool daftarRelawanKeKegiatan(ListRelawan &LR, ListKegiatan LK, string idRelawan, string kodeKegiatan, string peran, int jamKontribusi) {
    bool sukses = false;
    adrParent P = findRelawan(LR, idRelawan);
    adrChild C = findKegiatan(LK, kodeKegiatan);

    if (P == nullptr) {
        cout << "[GAGAL] Relawan dengan ID '" << idRelawan << "' tidak ditemukan.\n";
    } else if (C == nullptr) {
        cout << "[GAGAL] Kegiatan dengan kode '" << kodeKegiatan << "' tidak ditemukan.\n";
    } else if (jamKontribusi <= 0) {
        cout << "[GAGAL] Jumlah jam kontribusi harus lebih dari 0.\n";
    } else if (isBerelasi(P, C)) {
        cout << "[GAGAL] Relawan " << P->info.nama << " sudah terdaftar pada kegiatan "
             << C->info.namaKegiatan << ".\n";
    } else {
        int terdaftar = countRelawanKegiatan(LR, C);
        if (terdaftar >= C->info.kebutuhanRelawan) {
            cout << "[GAGAL] Kuota relawan untuk kegiatan '" << C->info.namaKegiatan
                 << "' sudah penuh (" << terdaftar << "/" << C->info.kebutuhanRelawan << ").\n";
        } else if (hasJadwalBentrok(P, C->info.tanggal)) {
            cout << "[GAGAL] Jadwal bentrok! Relawan " << P->info.nama
                 << " sudah terdaftar pada kegiatan lain di tanggal "
                 << formatTanggal(C->info.tanggal) << ".\n";
        } else {
            adrRelasi R = allocateRelasi(peran, jamKontribusi, C);
            insertFirstRelasi(P, R);
            sukses = true;
            cout << "[BERHASIL] Relawan " << P->info.nama << " terdaftar di kegiatan '"
                 << C->info.namaKegiatan << "' sebagai " << peran
                 << " (" << jamKontribusi << " jam).\n";
        }
    }
    return sukses;
}

void tampilKegiatanKurangDanRekomendasi(ListRelawan LR, ListKegiatan LK, string keahlianDicari) {
    cout << "\n=== LAPORAN KEGIATAN KEKURANGAN RELAWAN & REKOMENDASI ===\n";
    if (keahlianDicari != "") {
        cout << "Filter Keahlian Rekomendasi: " << keahlianDicari << "\n";
    } else {
        cout << "Filter Keahlian Rekomendasi: Semua Keahlian\n";
    }

    string targetKeahlian = toLowerStr(keahlianDicari);
    adrChild C = LK.first;
    bool adaKekurangan = false;

    while (C != nullptr) {
        int terdaftar = countRelawanKegiatan(LR, C);
        if (terdaftar < C->info.kebutuhanRelawan) {
            adaKekurangan = true;
            int sisaKuota = C->info.kebutuhanRelawan - terdaftar;
            cout << "\n[" << C->info.kodeKegiatan << "] " << C->info.namaKegiatan
                 << " | Lokasi: " << C->info.lokasi
                 << " | Tanggal: " << formatTanggal(C->info.tanggal)
                 << " | Terisi: " << terdaftar << "/" << C->info.kebutuhanRelawan
                 << " (Kurang " << sisaKuota << " relawan)\n";
            cout << "   Rekomendasi Relawan yang Belum Terdaftar & Tersedia di Tanggal Tersebut:\n";

            adrParent P = LR.first;
            bool adaRekomendasi = false;
            while (P != nullptr) {
                bool sesuaiKeahlian = (targetKeahlian == "") || (toLowerStr(P->info.keahlian) == targetKeahlian);
                if (sesuaiKeahlian && !isBerelasi(P, C) && !hasJadwalBentrok(P, C->info.tanggal)) {
                    cout << "     - [" << P->info.idRelawan << "] " << P->info.nama
                         << " | Domisili: " << P->info.domisili
                         << " | Keahlian: " << P->info.keahlian << "\n";
                    adaRekomendasi = true;
                }
                P = P->next;
            }
            if (!adaRekomendasi) {
                cout << "     - Tidak ada relawan yang memenuhi kriteria & bebas jadwal.\n";
            }
        }
        C = C->next;
    }

    if (!adaKekurangan) {
        cout << "Seluruh kegiatan sosial sudah memenuhi kebutuhan kuota relawan.\n";
    }
}

void tampilRelawanJamTerbanyak(ListRelawan LR) {
    cout << "\n=== RELAWAN DENGAN TOTAL JAM KONTRIBUSI TERBANYAK ===\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        adrParent P = LR.first;
        int maxJam = -1;

        // Tahap 1: Cari nilai total jam kontribusi maksimum
        while (P != nullptr) {
            int total = hitungTotalJamRelawan(P);
            if (total > maxJam) {
                maxJam = total;
            }
            P = P->next;
        }

        if (maxJam <= 0) {
            cout << "Belum ada relawan yang memiliki catatan jam kontribusi.\n";
        } else {
            // Tahap 2: Tampilkan semua relawan yang memiliki jam == maxJam (mengakomodasi seri)
            cout << "Total Jam Kontribusi Tertinggi: " << maxJam << " jam\n";
            P = LR.first;
            while (P != nullptr) {
                int total = hitungTotalJamRelawan(P);
                if (total == maxJam) {
                    cout << "  * [" << P->info.idRelawan << "] " << P->info.nama
                         << " | Domisili: " << P->info.domisili
                         << " | Keahlian: " << P->info.keahlian
                         << " | Total: " << total << " jam\n";
                }
                P = P->next;
            }
        }
    }
}

// ==================== FUNGSIONALITAS SARAN (OPSIONAL) ====================
void cetakSertifikatRelawan(ListRelawan LR, int batasJam) {
    cout << "\n=== SERTIFIKAT APRESIASI RELAWAN (MINIMAL " << batasJam << " JAM) ===\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        adrParent P = LR.first;
        bool adaPenerima = false;

        while (P != nullptr) {
            int totalJam = hitungTotalJamRelawan(P);
            if (totalJam >= batasJam) {
                adaPenerima = true;
                cout << "+--------------------------------------------------------+\n";
                cout << "|            SERTIFIKAT APRESIASI RELAWAN SOSIAL         |\n";
                cout << "+--------------------------------------------------------+\n";
                cout << "  Diberikan kepada : " << P->info.nama << " (" << P->info.idRelawan << ")\n";
                cout << "  Keahlian / Kota  : " << P->info.keahlian << " / " << P->info.domisili << "\n";
                cout << "  Total Kontribusi : " << totalJam << " jam pengabdian sosial\n";
                cout << "  Status           : RELAWAN TELADAN\n";
                cout << "+--------------------------------------------------------+\n";
            }
            P = P->next;
        }

        if (!adaPenerima) {
            cout << "Belum ada relawan dengan total jam kontribusi >= " << batasJam << " jam.\n";
        }
    }
}

void notifikasiPembatalanKegiatan(ListRelawan LR, adrChild C) {
    if (C != nullptr) {
        cout << "\n=== PEMBERITAHUAN PEMBATALAN KEGIATAN ===\n";
        cout << "Kegiatan [" << C->info.kodeKegiatan << "] " << C->info.namaKegiatan
             << " (" << formatTanggal(C->info.tanggal) << ", " << C->info.lokasi
             << ") DIBATALKAN.\n";
        cout << "Notifikasi dikirimkan kepada relawan terdaftar:\n";

        adrParent P = LR.first;
        bool adaTerdampak = false;
        while (P != nullptr) {
            if (isBerelasi(P, C)) {
                cout << "  -> [NOTIF] Yth. " << P->info.nama << " (" << P->info.idRelawan
                     << ", " << P->info.domisili << "): Jadwal Anda pada "
                     << formatTanggal(C->info.tanggal) << " telah dibatalkan.\n";
                adaTerdampak = true;
            }
            P = P->next;
        }
        if (!adaTerdampak) {
            cout << "  -> Tidak ada relawan yang terdampak (belum ada peserta terdaftar).\n";
        }
    }
}

void rekapKegiatanPerLokasi(ListKegiatan LK) {
    cout << "\n=== REKAP JUMLAH KEGIATAN SOSIAL PER LOKASI ===\n";
    if (LK.first == nullptr) {
        cout << "Belum ada data kegiatan sosial.\n";
    } else {
        adrChild C = LK.first;
        int nomor = 1;

        while (C != nullptr) {
            string lokSekarang = toLowerStr(C->info.lokasi);

            // Cek apakah lokasi ini sudah pernah dihitung di node sebelumnya
            adrChild cek = LK.first;
            bool sudahDihitung = false;
            while (cek != C && !sudahDihitung) {
                if (toLowerStr(cek->info.lokasi) == lokSekarang) {
                    sudahDihitung = true;
                } else {
                    cek = cek->next;
                }
            }

            if (!sudahDihitung) {
                int jumlah = 0;
                adrChild hitung = C;
                while (hitung != nullptr) {
                    if (toLowerStr(hitung->info.lokasi) == lokSekarang) {
                        jumlah = jumlah + 1;
                    }
                    hitung = hitung->next;
                }
                cout << nomor << ". Lokasi: " << C->info.lokasi
                     << " -> " << jumlah << " kegiatan\n";
                nomor = nomor + 1;
            }

            C = C->next;
        }
    }
}



// ==================== INISIALISASI & ALOKASI ====================
void createBST(adrBST &root) {
    root = nullptr;
}

adrBST allocateNodeBST(int tanggal, adrChild ptrKegiatan) {
    adrBST nodeBaru = new NodeBST;
    nodeBaru->tanggal = tanggal;
    nodeBaru->ptrKegiatan = ptrKegiatan;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

// ==================== OPERASI DASAR BST (REKURSIF) ====================
void insertBST(adrBST &root, adrBST nodeBaru) {
    if (nodeBaru != nullptr) {
        if (root == nullptr) {
            root = nodeBaru;
        } else if (nodeBaru->tanggal < root->tanggal) {
            insertBST(root->left, nodeBaru);
        } else {
            // Aturan key kembar: tanggal >= root->tanggal masuk ke subtree kanan
            insertBST(root->right, nodeBaru);
        }
    }
}

adrBST searchBST(adrBST root, int tanggal) {
    adrBST hasil = nullptr;
    if (root == nullptr) {
        hasil = nullptr;
    } else if (tanggal == root->tanggal) {
        hasil = root;
    } else if (tanggal < root->tanggal) {
        hasil = searchBST(root->left, tanggal);
    } else {
        hasil = searchBST(root->right, tanggal);
    }
    return hasil;
}

void searchSemuaTanggalBST(adrBST root, ListRelawan LR, int tanggal, int &jumlahDitemukan) {
    if (root != nullptr) {
        if (tanggal < root->tanggal) {
            searchSemuaTanggalBST(root->left, LR, tanggal, jumlahDitemukan);
        } else if (tanggal > root->tanggal) {
            searchSemuaTanggalBST(root->right, LR, tanggal, jumlahDitemukan);
        } else {
            if (root->ptrKegiatan != nullptr) {
                int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
                jumlahDitemukan = jumlahDitemukan + 1;
                cout << "  " << jumlahDitemukan << ". [" << root->ptrKegiatan->info.kodeKegiatan << "] "
                     << root->ptrKegiatan->info.namaKegiatan
                     << " | Lokasi: " << root->ptrKegiatan->info.lokasi
                     << " | Tanggal: " << formatTanggal(root->tanggal)
                     << " | Relawan Terdaftar: " << terdaftar << "/" << root->ptrKegiatan->info.kebutuhanRelawan << "\n";
            }
            // Cek subtree kanan karena key kembar selalu masuk ke kanan
            searchSemuaTanggalBST(root->right, LR, tanggal, jumlahDitemukan);
        }
    }
}

adrBST findMinBST(adrBST root) {
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (root->left == nullptr) {
            hasil = root;
        } else {
            hasil = findMinBST(root->left);
        }
    }
    return hasil;
}

adrBST findMaxBST(adrBST root) {
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (root->right == nullptr) {
            hasil = root;
        } else {
            hasil = findMaxBST(root->right);
        }
    }
    return hasil;
}

void deleteBST(adrBST &root, int tanggal, adrChild targetChild, bool &berhasil) {
    if (root == nullptr) {
        berhasil = false;
    } else if (tanggal < root->tanggal) {
        deleteBST(root->left, tanggal, targetChild, berhasil);
    } else if (tanggal > root->tanggal) {
        deleteBST(root->right, tanggal, targetChild, berhasil);
    } else {
        // Tanggal cocok; pastikan ptrKegiatan juga cocok (penanganan key kembar)
        if (root->ptrKegiatan != targetChild) {
            deleteBST(root->right, tanggal, targetChild, berhasil);
        } else {
            // Node target ditemukan
            if (root->left == nullptr && root->right == nullptr) {
                // Kasus 1: Node daun (0 anak)
                delete root;
                root = nullptr;
                berhasil = true;
            } else if (root->left == nullptr) {
                // Kasus 2a: Hanya punya anak kanan
                adrBST hapus = root;
                root = root->right;
                hapus->right = nullptr;
                delete hapus;
                berhasil = true;
            } else if (root->right == nullptr) {
                // Kasus 2b: Hanya punya anak kiri
                adrBST hapus = root;
                root = root->left;
                hapus->left = nullptr;
                delete hapus;
                berhasil = true;
            } else {
                // Kasus 3: Punya 2 anak -> ganti dengan in-order successor (min di subtree kanan)
                adrBST succ = findMinBST(root->right);
                root->tanggal = succ->tanggal;
                root->ptrKegiatan = succ->ptrKegiatan;
                bool hapusSucc = false;
                deleteBST(root->right, succ->tanggal, succ->ptrKegiatan, hapusSucc);
                berhasil = true;
            }
        }
    }
}

void inOrder(adrBST root, ListRelawan LR) {
    if (root != nullptr) {
        inOrder(root->left, LR);
        if (root->ptrKegiatan != nullptr) {
            int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
            cout << "  - " << formatTanggal(root->tanggal) << " (" << root->tanggal << ") | "
                 << "[" << root->ptrKegiatan->info.kodeKegiatan << "] "
                 << root->ptrKegiatan->info.namaKegiatan
                 << " | Lokasi: " << root->ptrKegiatan->info.lokasi
                 << " | Terdaftar: " << terdaftar << "/" << root->ptrKegiatan->info.kebutuhanRelawan << "\n";
        }
        inOrder(root->right, LR);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        if (root->ptrKegiatan != nullptr) {
            cout << "  [" << root->tanggal << " - " << root->ptrKegiatan->info.kodeKegiatan << "]";
        }
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        if (root->ptrKegiatan != nullptr) {
            cout << "  [" << root->tanggal << " - " << root->ptrKegiatan->info.kodeKegiatan << "]";
        }
    }
}

int heightBST(adrBST root) {
    int tinggi = 0;
    if (root != nullptr) {
        int tinggiKiri = heightBST(root->left);
        int tinggiKanan = heightBST(root->right);
        if (tinggiKiri > tinggiKanan) {
            tinggi = 1 + tinggiKiri;
        } else {
            tinggi = 1 + tinggiKanan;
        }
    }
    return tinggi;
}

int countNodeBST(adrBST root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
    return jumlah;
}

void statBST(adrBST root) {
    cout << "\n--- STATISTIK POHON BST KALENDER KEGIATAN ---\n";
    if (root == nullptr) {
        cout << "Pohon BST masih kosong.\n";
    } else {
        adrBST nodeMin = findMinBST(root);
        adrBST nodeMax = findMaxBST(root);
        int totalNode = countNodeBST(root);
        int tinggiPohon = heightBST(root);

        cout << "Total Node Kegiatan : " << totalNode << "\n";
        cout << "Tinggi Pohon BST    : " << tinggiPohon << "\n";
        if (nodeMin != nullptr && nodeMin->ptrKegiatan != nullptr) {
            cout << "Kegiatan Paling Awal: " << formatTanggal(nodeMin->tanggal)
                 << " - [" << nodeMin->ptrKegiatan->info.kodeKegiatan << "] "
                 << nodeMin->ptrKegiatan->info.namaKegiatan << "\n";
        }
        if (nodeMax != nullptr && nodeMax->ptrKegiatan != nullptr) {
            cout << "Kegiatan Paling Akhir: " << formatTanggal(nodeMax->tanggal)
                 << " - [" << nodeMax->ptrKegiatan->info.kodeKegiatan << "] "
                 << nodeMax->ptrKegiatan->info.namaKegiatan << "\n";
        }
    }
}

// ==================== FUNGSIONALITAS KHUSUS 2 (BST) ====================
void tampilKegiatanRentangTanggal(adrBST root, ListRelawan LR, int tglAwal, int tglAkhir, int &jumlahDitemukan) {
    if (root != nullptr) {
        // Pruning subtree kiri: hanya telusuri jika tanggal node saat ini > tglAwal
        if (root->tanggal > tglAwal) {
            tampilKegiatanRentangTanggal(root->left, LR, tglAwal, tglAkhir, jumlahDitemukan);
        }

        // Proses node saat ini jika berada dalam rentang [tglAwal, tglAkhir]
        if (root->tanggal >= tglAwal && root->tanggal <= tglAkhir) {
            if (root->ptrKegiatan != nullptr) {
                int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
                jumlahDitemukan = jumlahDitemukan + 1;
                cout << "  " << jumlahDitemukan << ". " << formatTanggal(root->tanggal)
                     << " (" << root->tanggal << ") | [" << root->ptrKegiatan->info.kodeKegiatan << "] "
                     << root->ptrKegiatan->info.namaKegiatan
                     << " | Lokasi: " << root->ptrKegiatan->info.lokasi
                     << " | Relawan Terdaftar: " << terdaftar << "/" << root->ptrKegiatan->info.kebutuhanRelawan << "\n";
            }
        }

        // Pruning subtree kanan: telusuri jika tanggal node saat ini <= tglAkhir (mendukung key kembar)
        if (root->tanggal <= tglAkhir) {
            tampilKegiatanRentangTanggal(root->right, LR, tglAwal, tglAkhir, jumlahDitemukan);
        }
    }
}

void deleteAllBST(adrBST &root) {
    if (root != nullptr) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = nullptr;
    }
}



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

