#ifndef BST_H
#define BST_H

#include "mll.h"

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
