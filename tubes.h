#ifndef TUBES_H
#define TUBES_H

#include <iostream>
#include <string>

using namespace std;

// struct MLL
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
    int tanggal;
    int kebutuhanRelawan;
};

typedef struct ElmRelawan *adrParent;
typedef struct ElmKegiatan *adrChild;
typedef struct ElmRelasi *adrRelasi;

struct ElmKegiatan {
    Kegiatan info;
    adrChild next;
};

struct ElmRelasi {
    string peran;
    int jamKontribusi;
    adrChild ptrKegiatan;
    adrRelasi next;
};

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

// inisialisasi MLL
void createListRelawan(ListRelawan &LR);
void createListKegiatan(ListKegiatan &LK);

adrParent allocateRelawan(Relawan data);
adrChild allocateKegiatan(Kegiatan data);
adrRelasi allocateRelasi(string peran, int jamKontribusi, adrChild ptrKegiatan);

// operasi MLL
void insertFirstRelawan(ListRelawan &LR, adrParent P);
void insertLastKegiatan(ListKegiatan &LK, adrChild C);
void insertFirstRelasi(adrParent &P, adrRelasi R);

adrParent findRelawan(ListRelawan LR, string idRelawan);
adrChild findKegiatan(ListKegiatan LK, string kodeKegiatan);
bool isBerelasi(adrParent P, adrChild C);
bool hasJadwalBentrok(adrParent P, int tanggal);

void deleteRelasi(adrParent &P, adrChild C, bool &berhasil);
void deleteRelawan(ListRelawan &LR, string idRelawan, bool &berhasil);
void deleteKegiatan(ListRelawan &LR, ListKegiatan &LK, string kodeKegiatan, adrChild &deletedChild, bool &berhasil);

int countRelawanKegiatan(ListRelawan LR, adrChild C);
int hitungTotalJamRelawan(adrParent P);
void showListRelawanSaja(ListRelawan LR);
void showListKegiatanSaja(ListRelawan LR, ListKegiatan LK);
void showAllRelawan(ListRelawan LR);
void showAllKegiatan(ListRelawan LR, ListKegiatan LK);
void showAllData(ListRelawan LR, ListKegiatan LK);

// fitur khusus
bool daftarRelawanKeKegiatan(ListRelawan &LR, ListKegiatan LK, string idRelawan, string kodeKegiatan, string peran, int jamKontribusi);
void tampilKegiatanKurangDanRekomendasi(ListRelawan LR, ListKegiatan LK, string keahlianDicari);
void tampilRelawanJamTerbanyak(ListRelawan LR);

// fitur tambahan
void cetakSertifikatRelawan(ListRelawan LR, int batasJam);
void notifikasiPembatalanKegiatan(ListRelawan LR, adrChild C);
void rekapKegiatanPerLokasi(ListKegiatan LK);

string formatTanggal(int tanggal);
string padTeks(string teks, int lebar);

// struct BST
typedef struct NodeBST *adrBST;

struct NodeBST {
    int tanggal;
    adrChild ptrKegiatan;
    adrBST left;
    adrBST right;
};

// operasi BST
void createBST(adrBST &root);
adrBST allocateNodeBST(int tanggal, adrChild ptrKegiatan);

void insertBST(adrBST &root, adrBST nodeBaru);
adrBST searchBST(adrBST root, int tanggal);
void searchSemuaTanggalBST(adrBST root, ListRelawan LR, int tanggal, int &jumlahDitemukan);
void deleteBST(adrBST &root, int tanggal, adrChild targetChild, bool &berhasil);

void inOrder(adrBST root, ListRelawan LR);
void preOrder(adrBST root);
void postOrder(adrBST root);

adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
int heightBST(adrBST root);
int countNodeBST(adrBST root);
void statBST(adrBST root);

void tampilKegiatanRentangTanggal(adrBST root, ListRelawan LR, int tglAwal, int tglAkhir, int &jumlahDitemukan);
void deleteAllBST(adrBST &root);

#endif
