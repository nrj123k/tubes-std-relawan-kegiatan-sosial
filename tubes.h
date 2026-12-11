#ifndef TUBES_H
#define TUBES_H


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


#endif

