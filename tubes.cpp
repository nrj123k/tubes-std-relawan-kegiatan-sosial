#include "tubes.h"


// helper string & tanggal
string toLowerStr(string s) {
    /* I.S. s terdefinisi
       F.S. Mengembalikan string s dalam huruf kecil seluruhnya */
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
    /* I.S. tanggal berformat integer YYYYMMDD
       F.S. Mengembalikan string tanggal berformat DD-MM-YYYY */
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

string padTeks(string teks, int lebar) {
    /* I.S. teks dan lebar kolom terdefinisi
       F.S. Mengembalikan string teks sepanjang tepat lebar karakter (dipotong atau ditambah spasi) */
    string hasil = teks;
    int panjang = (int)hasil.length();
    if (panjang > lebar) {
        if (lebar > 3) {
            hasil = hasil.substr(0, lebar - 3) + "...";
        } else {
            hasil = hasil.substr(0, lebar);
        }
    } else {
        int i = panjang;
        while (i < lebar) {
            hasil = hasil + " ";
            i = i + 1;
        }
    }
    return hasil;
}

// inisialisasi MLL
void createListRelawan(ListRelawan &LR) {
    /* I.S. Sembarang
       F.S. Terbentuk ListRelawan kosong (LR.first = nullptr) */
    LR.first = nullptr;
}

void createListKegiatan(ListKegiatan &LK) {
    /* I.S. Sembarang
       F.S. Terbentuk ListKegiatan kosong (LK.first = nullptr, LK.last = nullptr) */
    LK.first = nullptr;
    LK.last = nullptr;
}

adrParent allocateRelawan(Relawan data) {
    /* I.S. data relawan terdefinisi
       F.S. Mengembalikan alamat node ElmRelawan baru berisi data */
    adrParent P = new ElmRelawan;
    P->info = data;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

adrChild allocateKegiatan(Kegiatan data) {
    /* I.S. data kegiatan terdefinisi
       F.S. Mengembalikan alamat node ElmKegiatan baru berisi data */
    adrChild C = new ElmKegiatan;
    C->info = data;
    C->next = nullptr;
    return C;
}

adrRelasi allocateRelasi(string peran, int jamKontribusi, adrChild ptrKegiatan) {
    /* I.S. peran, jamKontribusi, dan ptrKegiatan terdefinisi
       F.S. Mengembalikan alamat node ElmRelasi baru yang menunjuk ke ptrKegiatan */
    adrRelasi R = new ElmRelasi;
    R->peran = peran;
    R->jamKontribusi = jamKontribusi;
    R->ptrKegiatan = ptrKegiatan;
    R->next = nullptr;
    return R;
}

// operasi MLL
void insertFirstRelawan(ListRelawan &LR, adrParent P) {
    /* I.S. LR mungkin kosong, P terdefinisi
       F.S. P ditambahkan sebagai elemen pertama pada ListRelawan LR */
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
    /* I.S. LK mungkin kosong, C terdefinisi
       F.S. C ditambahkan sebagai elemen terakhir pada ListKegiatan LK */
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
    /* I.S. P dan R terdefinisi, list relasi P mungkin kosong
       F.S. R ditambahkan sebagai elemen pertama pada list relasi milik P */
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
    /* I.S. LR mungkin kosong, idRelawan terdefinisi
       F.S. Mengembalikan alamat node Relawan jika ditemukan, nullptr jika tidak ada */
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
    /* I.S. LK mungkin kosong, kodeKegiatan terdefinisi
       F.S. Mengembalikan alamat node Kegiatan jika ditemukan, nullptr jika tidak ada */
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
    /* I.S. P dan C terdefinisi
       F.S. Mengembalikan true jika relawan P terdaftar pada kegiatan C, false jika tidak */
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
    /* I.S. P dan tanggal terdefinisi
       F.S. Mengembalikan true jika relawan P sudah memiliki kegiatan pada tanggal tersebut */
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
    /* I.S. P dan C terdefinisi
       F.S. Jika relasi P ke C ditemukan, node relasi dihapus dan berhasil = true */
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
    /* I.S. LR mungkin kosong, idRelawan terdefinisi
       F.S. Jika ditemukan, node relawan beserta seluruh relasinya dihapus dan berhasil = true */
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
    /* I.S. LR, LK, dan kodeKegiatan terdefinisi
       F.S. Relasi menuju kegiatan dihapus dari semua parent, node child dilepas dari LK dan dikembalikan via deletedChild */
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
        adrParent P = LR.first;
        while (P != nullptr) {
            bool hapusRel = false;
            deleteRelasi(P, C, hapusRel);
            P = P->next;
        }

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
        deletedChild = C;
        berhasil = true;
    }
}

int countRelawanKegiatan(ListRelawan LR, adrChild C) {
    /* I.S. LR dan C terdefinisi
       F.S. Mengembalikan jumlah relawan yang terdaftar pada kegiatan C */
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
    /* I.S. P terdefinisi
       F.S. Mengembalikan akumulasi jamKontribusi dari seluruh relasi milik P */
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

void showListRelawanSaja(ListRelawan LR) {
    /* I.S. LR mungkin kosong
       F.S. Menampilkan daftar seluruh relawan saja dalam bentuk tabel */
    cout << "\n=== DAFTAR RELAWAN (LIST PARENT) ===\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        string garis = "+----+----------+----------------------+--------------+--------------+-----------+";
        cout << garis << "\n";
        cout << "| " << padTeks("No", 2)
             << " | " << padTeks("ID", 8)
             << " | " << padTeks("Nama Relawan", 20)
             << " | " << padTeks("Domisili", 12)
             << " | " << padTeks("Keahlian", 12)
             << " | " << padTeks("Total Jam", 9) << " |\n";
        cout << garis << "\n";

        adrParent P = LR.first;
        int nomor = 1;
        while (P != nullptr) {
            int totalJam = hitungTotalJamRelawan(P);
            cout << "| " << padTeks(to_string(nomor), 2)
                 << " | " << padTeks(P->info.idRelawan, 8)
                 << " | " << padTeks(P->info.nama, 20)
                 << " | " << padTeks(P->info.domisili, 12)
                 << " | " << padTeks(P->info.keahlian, 12)
                 << " | " << padTeks(to_string(totalJam) + " jam", 9) << " |\n";
            P = P->next;
            nomor = nomor + 1;
        }
        cout << garis << "\n";
    }
}

void showListKegiatanSaja(ListRelawan LR, ListKegiatan LK) {
    /* I.S. LR dan LK mungkin kosong
       F.S. Menampilkan daftar seluruh kegiatan sosial saja dalam bentuk tabel */
    cout << "\n=== DAFTAR KEGIATAN SOSIAL (LIST CHILD) ===\n";
    if (LK.first == nullptr) {
        cout << "Belum ada data kegiatan sosial.\n";
    } else {
        string garis = "+----+----------+--------------------------+--------------+------------+-------+";
        cout << garis << "\n";
        cout << "| " << padTeks("No", 2)
             << " | " << padTeks("Kode", 8)
             << " | " << padTeks("Nama Kegiatan", 24)
             << " | " << padTeks("Lokasi", 12)
             << " | " << padTeks("Tanggal", 10)
             << " | " << padTeks("Kuota", 5) << " |\n";
        cout << garis << "\n";

        adrChild C = LK.first;
        int nomor = 1;
        while (C != nullptr) {
            int terdaftar = countRelawanKegiatan(LR, C);
            string strKuota = to_string(terdaftar) + "/" + to_string(C->info.kebutuhanRelawan);
            cout << "| " << padTeks(to_string(nomor), 2)
                 << " | " << padTeks(C->info.kodeKegiatan, 8)
                 << " | " << padTeks(C->info.namaKegiatan, 24)
                 << " | " << padTeks(C->info.lokasi, 12)
                 << " | " << padTeks(formatTanggal(C->info.tanggal), 10)
                 << " | " << padTeks(strKuota, 5) << " |\n";
            C = C->next;
            nomor = nomor + 1;
        }
        cout << garis << "\n";
    }
}

void showAllRelawan(ListRelawan LR) {
    /* I.S. LR mungkin kosong
       F.S. Seluruh data relawan beserta kegiatan yang diikuti ditampilkan dalam bentuk tabel */
    cout << "\n=== DAFTAR RELAWAN & KEGIATAN YANG DIIKUTI (PARENT -> RELASI -> CHILD) ===\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        string garis = "+----------+------------------+------------+--------------------------+------------+------------------+-------+";
        cout << garis << "\n";
        cout << "| " << padTeks("ID", 8)
             << " | " << padTeks("Nama Relawan", 16)
             << " | " << padTeks("Keahlian", 10)
             << " | " << padTeks("Kegiatan Diikuti", 24)
             << " | " << padTeks("Tanggal", 10)
             << " | " << padTeks("Peran", 16)
             << " | " << padTeks("Jam", 5) << " |\n";
        cout << garis << "\n";

        adrParent P = LR.first;
        while (P != nullptr) {
            adrRelasi R = P->firstRelasi;
            if (R == nullptr) {
                cout << "| " << padTeks(P->info.idRelawan, 8)
                     << " | " << padTeks(P->info.nama, 16)
                     << " | " << padTeks(P->info.keahlian, 10)
                     << " | " << padTeks("(Belum ikut kegiatan)", 24)
                     << " | " << padTeks("-", 10)
                     << " | " << padTeks("-", 16)
                     << " | " << padTeks("0", 5) << " |\n";
            } else {
                bool barisPertama = true;
                while (R != nullptr) {
                    string colId = "";
                    string colNama = "";
                    string colAhli = "";
                    if (barisPertama) {
                        colId = P->info.idRelawan;
                        colNama = P->info.nama;
                        colAhli = P->info.keahlian;
                        barisPertama = false;
                    }
                    string namaKeg = "-";
                    string tglKeg = "-";
                    if (R->ptrKegiatan != nullptr) {
                        namaKeg = "[" + R->ptrKegiatan->info.kodeKegiatan + "] " + R->ptrKegiatan->info.namaKegiatan;
                        tglKeg = formatTanggal(R->ptrKegiatan->info.tanggal);
                    }
                    cout << "| " << padTeks(colId, 8)
                         << " | " << padTeks(colNama, 16)
                         << " | " << padTeks(colAhli, 10)
                         << " | " << padTeks(namaKeg, 24)
                         << " | " << padTeks(tglKeg, 10)
                         << " | " << padTeks(R->peran, 16)
                         << " | " << padTeks(to_string(R->jamKontribusi), 5) << " |\n";
                    R = R->next;
                }
            }
            cout << garis << "\n";
            P = P->next;
        }
    }
}

void showAllKegiatan(ListRelawan LR, ListKegiatan LK) {
    /* I.S. LR dan LK mungkin kosong
       F.S. Seluruh data kegiatan beserta daftar relawan terdaftar ditampilkan dalam bentuk tabel */
    cout << "\n=== DAFTAR KEGIATAN SOSIAL & PESERTA TERDAFTAR (LIST CHILD) ===\n";
    if (LK.first == nullptr) {
        cout << "Belum ada data kegiatan sosial.\n";
    } else {
        string garis = "+--------+------------------------+-----------+------------+-------+--------+------------------+------------------+-------+";
        cout << garis << "\n";
        cout << "| " << padTeks("Kode", 6)
             << " | " << padTeks("Nama Kegiatan", 22)
             << " | " << padTeks("Lokasi", 9)
             << " | " << padTeks("Tanggal", 10)
             << " | " << padTeks("Kuota", 5)
             << " | " << padTeks("ID Rel", 6)
             << " | " << padTeks("Nama Peserta", 16)
             << " | " << padTeks("Peran", 16)
             << " | " << padTeks("Jam", 5) << " |\n";
        cout << garis << "\n";

        adrChild C = LK.first;
        while (C != nullptr) {
            int terdaftar = countRelawanKegiatan(LR, C);
            string strKuota = to_string(terdaftar) + "/" + to_string(C->info.kebutuhanRelawan);

            adrParent P = LR.first;
            bool adaPeserta = false;
            bool barisPertama = true;
            while (P != nullptr) {
                adrRelasi R = P->firstRelasi;
                bool ketemuDiParent = false;
                while (R != nullptr && !ketemuDiParent) {
                    if (R->ptrKegiatan == C) {
                        string colKode = "";
                        string colNamaKeg = "";
                        string colLok = "";
                        string colTgl = "";
                        string colKuota = "";
                        if (barisPertama) {
                            colKode = C->info.kodeKegiatan;
                            colNamaKeg = C->info.namaKegiatan;
                            colLok = C->info.lokasi;
                            colTgl = formatTanggal(C->info.tanggal);
                            colKuota = strKuota;
                            barisPertama = false;
                        }
                        cout << "| " << padTeks(colKode, 6)
                             << " | " << padTeks(colNamaKeg, 22)
                             << " | " << padTeks(colLok, 9)
                             << " | " << padTeks(colTgl, 10)
                             << " | " << padTeks(colKuota, 5)
                             << " | " << padTeks(P->info.idRelawan, 6)
                             << " | " << padTeks(P->info.nama, 16)
                             << " | " << padTeks(R->peran, 16)
                             << " | " << padTeks(to_string(R->jamKontribusi), 5) << " |\n";
                        adaPeserta = true;
                        ketemuDiParent = true;
                    } else {
                        R = R->next;
                    }
                }
                P = P->next;
            }
            if (!adaPeserta) {
                cout << "| " << padTeks(C->info.kodeKegiatan, 6)
                     << " | " << padTeks(C->info.namaKegiatan, 22)
                     << " | " << padTeks(C->info.lokasi, 9)
                     << " | " << padTeks(formatTanggal(C->info.tanggal), 10)
                     << " | " << padTeks(strKuota, 5)
                     << " | " << padTeks("-", 6)
                     << " | " << padTeks("(Belum ada)", 16)
                     << " | " << padTeks("-", 16)
                     << " | " << padTeks("-", 5) << " |\n";
            }
            cout << garis << "\n";
            C = C->next;
        }
    }
}

void showAllData(ListRelawan LR, ListKegiatan LK) {
    /* I.S. LR dan LK mungkin kosong
       F.S. Seluruh data relawan dan kegiatan pada MLL ditampilkan ke layar */
    showAllRelawan(LR);
    showAllKegiatan(LR, LK);
}

// fitur khusus
bool daftarRelawanKeKegiatan(ListRelawan &LR, ListKegiatan LK, string idRelawan, string kodeKegiatan, string peran, int jamKontribusi) {
    /* I.S. LR, LK, idRelawan, kodeKegiatan, peran, dan jamKontribusi terdefinisi
       F.S. Jika kuota tersedia dan tidak bentrok jadwal, relasi ditambahkan ke parent dan mengembalikan true */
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
    /* I.S. LR, LK, dan keahlianDicari terdefinisi
       F.S. Menampilkan kegiatan yang masih kekurangan relawan beserta rekomendasi relawan sesuai keahlian dalam tabel */
    cout << "\n=== LAPORAN KEGIATAN KEKURANGAN RELAWAN & REKOMENDASI ===\n";
    if (keahlianDicari != "") {
        cout << "Filter Keahlian Rekomendasi: " << keahlianDicari << "\n";
    } else {
        cout << "Filter Keahlian Rekomendasi: Semua Keahlian\n";
    }

    string targetKeahlian = toLowerStr(keahlianDicari);
    adrChild C = LK.first;
    bool adaKekurangan = false;
    string garisRek = "+----------+----------------------+--------------+--------------+";

    while (C != nullptr) {
        int terdaftar = countRelawanKegiatan(LR, C);
        if (terdaftar < C->info.kebutuhanRelawan) {
            adaKekurangan = true;
            int sisaKuota = C->info.kebutuhanRelawan - terdaftar;
            cout << "\n[" << C->info.kodeKegiatan << "] " << C->info.namaKegiatan
                 << " | Lokasi: " << C->info.lokasi
                 << " | Tanggal: " << formatTanggal(C->info.tanggal)
                 << " | Kuota: " << terdaftar << "/" << C->info.kebutuhanRelawan
                 << " (Kurang " << sisaKuota << ")\n";
            cout << garisRek << "\n";
            cout << "| " << padTeks("ID", 8)
                 << " | " << padTeks("Rekomendasi Relawan", 20)
                 << " | " << padTeks("Domisili", 12)
                 << " | " << padTeks("Keahlian", 12) << " |\n";
            cout << garisRek << "\n";

            adrParent P = LR.first;
            bool adaRekomendasi = false;
            while (P != nullptr) {
                bool sesuaiKeahlian = (targetKeahlian == "") || (toLowerStr(P->info.keahlian) == targetKeahlian);
                if (sesuaiKeahlian && !isBerelasi(P, C) && !hasJadwalBentrok(P, C->info.tanggal)) {
                    cout << "| " << padTeks(P->info.idRelawan, 8)
                         << " | " << padTeks(P->info.nama, 20)
                         << " | " << padTeks(P->info.domisili, 12)
                         << " | " << padTeks(P->info.keahlian, 12) << " |\n";
                    adaRekomendasi = true;
                }
                P = P->next;
            }
            if (!adaRekomendasi) {
                cout << "| " << padTeks("-", 8)
                     << " | " << padTeks("Tidak ada kandidat", 20)
                     << " | " << padTeks("-", 12)
                     << " | " << padTeks("-", 12) << " |\n";
            }
            cout << garisRek << "\n";
        }
        C = C->next;
    }

    if (!adaKekurangan) {
        cout << "Seluruh kegiatan sosial sudah memenuhi kebutuhan kuota relawan.\n";
    }
}

void tampilRelawanJamTerbanyak(ListRelawan LR) {
    /* I.S. LR mungkin kosong
       F.S. Menampilkan relawan dengan total jam kontribusi paling banyak dalam tabel */
    cout << "\n=== RELAWAN DENGAN TOTAL JAM KONTRIBUSI TERBANYAK ===\n";
    if (LR.first == nullptr) {
        cout << "Belum ada data relawan.\n";
    } else {
        adrParent P = LR.first;
        int maxJam = -1;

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
            string garis = "+----------+----------------------+--------------+--------------+-----------+";
            cout << garis << "\n";
            cout << "| " << padTeks("ID", 8)
                 << " | " << padTeks("Nama Relawan", 20)
                 << " | " << padTeks("Domisili", 12)
                 << " | " << padTeks("Keahlian", 12)
                 << " | " << padTeks("Total Jam", 9) << " |\n";
            cout << garis << "\n";

            P = LR.first;
            while (P != nullptr) {
                int total = hitungTotalJamRelawan(P);
                if (total == maxJam) {
                    cout << "| " << padTeks(P->info.idRelawan, 8)
                         << " | " << padTeks(P->info.nama, 20)
                         << " | " << padTeks(P->info.domisili, 12)
                         << " | " << padTeks(P->info.keahlian, 12)
                         << " | " << padTeks(to_string(total) + " jam", 9) << " |\n";
                }
                P = P->next;
            }
            cout << garis << "\n";
        }
    }
}

// fitur tambahan
void cetakSertifikatRelawan(ListRelawan LR, int batasJam) {
    /* I.S. LR dan batasJam terdefinisi
       F.S. Menampilkan sertifikat apresiasi untuk setiap relawan dengan total jam >= batasJam */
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
    /* I.S. LR dan kegiatan C terdefinisi
       F.S. Menampilkan pemberitahuan pembatalan kegiatan ke seluruh relawan yang terdaftar pada C */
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
    /* I.S. LK mungkin kosong
       F.S. Menampilkan jumlah kegiatan sosial untuk setiap lokasi unik dalam tabel */
    cout << "\n=== REKAP JUMLAH KEGIATAN SOSIAL PER LOKASI ===\n";
    if (LK.first == nullptr) {
        cout << "Belum ada data kegiatan sosial.\n";
    } else {
        string garis = "+----+--------------------+-----------------+";
        cout << garis << "\n";
        cout << "| " << padTeks("No", 2)
             << " | " << padTeks("Lokasi", 18)
             << " | " << padTeks("Jumlah Kegiatan", 15) << " |\n";
        cout << garis << "\n";

        adrChild C = LK.first;
        int nomor = 1;

        while (C != nullptr) {
            string lokSekarang = toLowerStr(C->info.lokasi);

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
                cout << "| " << padTeks(to_string(nomor), 2)
                     << " | " << padTeks(C->info.lokasi, 18)
                     << " | " << padTeks(to_string(jumlah) + " kegiatan", 15) << " |\n";
                nomor = nomor + 1;
            }

            C = C->next;
        }
        cout << garis << "\n";
    }
}



// inisialisasi BST
void createBST(adrBST &root) {
    /* I.S. Sembarang
       F.S. Terbentuk pohon BST kosong (root = nullptr) */
    root = nullptr;
}

adrBST allocateNodeBST(int tanggal, adrChild ptrKegiatan) {
    /* I.S. tanggal dan ptrKegiatan terdefinisi
       F.S. Mengembalikan alamat NodeBST baru dengan left = nullptr dan right = nullptr */
    adrBST nodeBaru = new NodeBST;
    nodeBaru->tanggal = tanggal;
    nodeBaru->ptrKegiatan = ptrKegiatan;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

// operasi BST
void insertBST(adrBST &root, adrBST nodeBaru) {
    /* I.S. root mungkin kosong, nodeBaru terdefinisi
       F.S. nodeBaru disisipkan ke BST secara rekursif (tanggal >= root->tanggal masuk subtree kanan) */
    if (nodeBaru != nullptr) {
        if (root == nullptr) {
            root = nodeBaru;
        } else if (nodeBaru->tanggal < root->tanggal) {
            insertBST(root->left, nodeBaru);
        } else {
            insertBST(root->right, nodeBaru);
        }
    }
}

adrBST searchBST(adrBST root, int tanggal) {
    /* I.S. root mungkin kosong, tanggal terdefinisi
       F.S. Mengembalikan alamat NodeBST pertama dengan tanggal cocok, atau nullptr jika tidak ditemukan */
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
    /* I.S. root, LR, dan tanggal terdefinisi, jumlahDitemukan terinisialisasi
       F.S. Menampilkan seluruh kegiatan yang jatuh pada tanggal tersebut termasuk key kembar dalam tabel */
    if (root != nullptr) {
        if (tanggal < root->tanggal) {
            searchSemuaTanggalBST(root->left, LR, tanggal, jumlahDitemukan);
        } else if (tanggal > root->tanggal) {
            searchSemuaTanggalBST(root->right, LR, tanggal, jumlahDitemukan);
        } else {
            if (root->ptrKegiatan != nullptr) {
                int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
                string strKuota = to_string(terdaftar) + "/" + to_string(root->ptrKegiatan->info.kebutuhanRelawan);
                jumlahDitemukan = jumlahDitemukan + 1;
                cout << "| " << padTeks(to_string(jumlahDitemukan), 2)
                     << " | " << padTeks(formatTanggal(root->tanggal), 10)
                     << " | " << padTeks(root->ptrKegiatan->info.kodeKegiatan, 8)
                     << " | " << padTeks(root->ptrKegiatan->info.namaKegiatan, 24)
                     << " | " << padTeks(root->ptrKegiatan->info.lokasi, 12)
                     << " | " << padTeks(strKuota, 5) << " |\n";
            }
            searchSemuaTanggalBST(root->right, LR, tanggal, jumlahDitemukan);
        }
    }
}

adrBST findMinBST(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. Mengembalikan alamat NodeBST dengan tanggal paling awal (paling kiri) */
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
    /* I.S. root mungkin kosong
       F.S. Mengembalikan alamat NodeBST dengan tanggal paling akhir (paling kanan) */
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
    /* I.S. root, tanggal, dan targetChild terdefinisi
       F.S. Node BST yang cocok dengan tanggal dan targetChild dihapus secara rekursif dan berhasil = true */
    if (root == nullptr) {
        berhasil = false;
    } else if (tanggal < root->tanggal) {
        deleteBST(root->left, tanggal, targetChild, berhasil);
    } else if (tanggal > root->tanggal) {
        deleteBST(root->right, tanggal, targetChild, berhasil);
    } else {
        if (root->ptrKegiatan != targetChild) {
            deleteBST(root->right, tanggal, targetChild, berhasil);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
                berhasil = true;
            } else if (root->left == nullptr) {
                adrBST hapus = root;
                root = root->right;
                hapus->right = nullptr;
                delete hapus;
                berhasil = true;
            } else if (root->right == nullptr) {
                adrBST hapus = root;
                root = root->left;
                hapus->left = nullptr;
                delete hapus;
                berhasil = true;
            } else {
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
    /* I.S. root mungkin kosong, LR terdefinisi
       F.S. Menampilkan seluruh kegiatan secara terurut kronologis (Left - Root - Right) dalam baris tabel */
    if (root != nullptr) {
        inOrder(root->left, LR);
        if (root->ptrKegiatan != nullptr) {
            int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
            string strKuota = to_string(terdaftar) + "/" + to_string(root->ptrKegiatan->info.kebutuhanRelawan);
            cout << "| " << padTeks(formatTanggal(root->tanggal), 10)
                 << " | " << padTeks(root->ptrKegiatan->info.kodeKegiatan, 8)
                 << " | " << padTeks(root->ptrKegiatan->info.namaKegiatan, 24)
                 << " | " << padTeks(root->ptrKegiatan->info.lokasi, 12)
                 << " | " << padTeks(strKuota, 5) << " |\n";
        }
        inOrder(root->right, LR);
    }
}

void preOrder(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. Menampilkan node BST dengan urutan Pre-Order (Root - Left - Right) */
    if (root != nullptr) {
        if (root->ptrKegiatan != nullptr) {
            cout << "  [" << root->tanggal << " - " << root->ptrKegiatan->info.kodeKegiatan << "]";
        }
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. Menampilkan node BST dengan urutan Post-Order (Left - Right - Root) */
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        if (root->ptrKegiatan != nullptr) {
            cout << "  [" << root->tanggal << " - " << root->ptrKegiatan->info.kodeKegiatan << "]";
        }
    }
}

int heightBST(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. Mengembalikan tinggi pohon BST (0 jika kosong) */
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
    /* I.S. root mungkin kosong
       F.S. Mengembalikan total jumlah node yang ada di dalam BST */
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
    return jumlah;
}

void statBST(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. Menampilkan total node, tinggi pohon, kegiatan paling awal, dan kegiatan paling akhir */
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

// cari rentang tanggal BST
void tampilKegiatanRentangTanggal(adrBST root, ListRelawan LR, int tglAwal, int tglAkhir, int &jumlahDitemukan) {
    /* I.S. root, LR, tglAwal, tglAkhir terdefinisi, jumlahDitemukan terinisialisasi
       F.S. Menampilkan kegiatan dalam rentang [tglAwal..tglAkhir] secara terurut beserta jumlah relawan dalam baris tabel */
    if (root != nullptr) {
        if (root->tanggal > tglAwal) {
            tampilKegiatanRentangTanggal(root->left, LR, tglAwal, tglAkhir, jumlahDitemukan);
        }

        if (root->tanggal >= tglAwal && root->tanggal <= tglAkhir) {
            if (root->ptrKegiatan != nullptr) {
                int terdaftar = countRelawanKegiatan(LR, root->ptrKegiatan);
                string strKuota = to_string(terdaftar) + "/" + to_string(root->ptrKegiatan->info.kebutuhanRelawan);
                jumlahDitemukan = jumlahDitemukan + 1;
                cout << "| " << padTeks(to_string(jumlahDitemukan), 2)
                     << " | " << padTeks(formatTanggal(root->tanggal), 10)
                     << " | " << padTeks(root->ptrKegiatan->info.kodeKegiatan, 8)
                     << " | " << padTeks(root->ptrKegiatan->info.namaKegiatan, 24)
                     << " | " << padTeks(root->ptrKegiatan->info.lokasi, 12)
                     << " | " << padTeks(strKuota, 5) << " |\n";
            }
        }

        if (root->tanggal <= tglAkhir) {
            tampilKegiatanRentangTanggal(root->right, LR, tglAwal, tglAkhir, jumlahDitemukan);
        }
    }
}

void deleteAllBST(adrBST &root) {
    /* I.S. root mungkin kosong
       F.S. Seluruh node pada BST dihapus secara rekursif dan root = nullptr */
    if (root != nullptr) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = nullptr;
    }
}

