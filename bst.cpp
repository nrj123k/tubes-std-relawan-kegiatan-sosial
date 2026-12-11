#include "bst.h"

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
