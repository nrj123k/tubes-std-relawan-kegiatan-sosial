#include "tubes.h"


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

