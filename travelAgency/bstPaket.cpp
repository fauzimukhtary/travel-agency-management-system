#include "bstPaket.h"

void createBSTPaket(addressBSTPaket &root) {
    /* I.S.: root sembarang.
       F.S.: root bernilai nullptr, tree kosong.*/
    root = nullptr;
}

addressBSTPaket alokasiNodeBSTPaket(int harga, addressPaket paket) {
    /* I.S.: harga dan alamat elemen paket (paket) diberikan.
       F.S.: node baru terbentuk dengan key harga dan pointer paket, left dan right bernilai nullptr;
             alamat node dikembalikan.*/
    addressBSTPaket p = new nodeBSTPaket;
    p->harga = harga;
    p->paket = paket;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void dealokasiNodeBSTPaket(addressBSTPaket &p) {
    /* I.S.: p adalah node BST yang sudah terlepas dari tree (atau akan dibuang).
       F.S.: memori node p dibebaskan dan p bernilai nullptr;
             elemen Paket pada list tidak dihapus.*/
    delete p;
    p = nullptr;
}

bool isEmptyBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: mengembalikan true jika tree kosong, false jika tidak.*/
    return root == nullptr;
}

void insertBSTPaket(addressBSTPaket &root, addressBSTPaket p) {
    /* I.S.: tree terdefinisi, p adalah node yang sudah dialokasi.
       F.S.: node ditambahkan; harga lebih kecil ke kiri, harga sama atau lebih besar ke kanan.*/
    if (p != nullptr) {
        if (root == nullptr) {
            root = p;
        } else if (p->harga < root->harga) {
            insertBSTPaket(root->left, p);
        } else {
            insertBSTPaket(root->right, p);
        }
    }
}

addressBSTPaket findMinNodeBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: node dengan harga terkecil dikembalikan, nullptr jika tree kosong.*/
    addressBSTPaket p = root;
    if (p != nullptr) {
        while (p->left != nullptr) {
            p = p->left;
        }
    }
    return p;
}

addressBSTPaket findMaxNodeBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: node dengan harga terbesar dikembalikan, nullptr jika tree kosong.*/
    addressBSTPaket p = root;
    if (p != nullptr) {
        while (p->right != nullptr) {
            p = p->right;
        }
    }
    return p;
}

addressBSTPaket detachMinNodeBSTPaket(addressBSTPaket &root) {
    /* I.S.: tree (subtree) terdefinisi, boleh kosong.
       F.S.: node paling kiri dilepas dari tree dan dikembalikan, anak kanannya menggantikan posisinya;
             nullptr jika tree kosong.*/
    addressBSTPaket p = nullptr;
    if (root != nullptr) {
        if (root->left == nullptr) {
            p = root;
            root = root->right;
            p->right = nullptr;
        } else {
            p = detachMinNodeBSTPaket(root->left);
        }
    }
    return p;
}

void deleteBSTPaket(addressBSTPaket &root, int harga, addressPaket paket, bool &berhasil) {
    /* I.S.: tree terdefinisi, harga dan pointer paket target diberikan.
       F.S.: node target tidak ada lagi dan struktur BST tetap valid;
             berhasil bernilai true jika node dengan harga dan pointer paket yang sama ditemukan, false jika tidak.*/
    addressBSTPaket temp;
    addressBSTPaket pengganti;
    if (root == nullptr) {
        berhasil = false;
    } else if (harga < root->harga) {
        deleteBSTPaket(root->left, harga, paket, berhasil);
    } else if (harga > root->harga) {
        deleteBSTPaket(root->right, harga, paket, berhasil);
    } else if (root->paket != paket) {
        deleteBSTPaket(root->right, harga, paket, berhasil);
    } else {
        berhasil = true;
        if (root->left == nullptr && root->right == nullptr) {
            dealokasiNodeBSTPaket(root);
        } else if (root->left == nullptr) {
            temp = root;
            root = root->right;
            temp->right = nullptr;
            dealokasiNodeBSTPaket(temp);
        } else if (root->right == nullptr) {
            temp = root;
            root = root->left;
            temp->left = nullptr;
            dealokasiNodeBSTPaket(temp);
        } else {
            pengganti = detachMinNodeBSTPaket(root->right);
            root->harga = pengganti->harga;
            root->paket = pengganti->paket;
            dealokasiNodeBSTPaket(pengganti);
        }
    }
}

void inorderBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: paket tertampil menaik berdasarkan harga.*/
    if (root != nullptr) {
        inorderBSTPaket(root->left);
        cout << "ID: " << root->paket->info.idPaket
             << " | Nama: " << root->paket->info.namaPaket
             << " | Harga: " << root->paket->info.harga
             << " | Durasi: " << root->paket->info.durasi << endl;
        inorderBSTPaket(root->right);
    }
}

void showTermurahBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: data paket dengan harga terkecil tertampil, atau pesan tree kosong jika tree kosong.*/
    addressBSTPaket p = findMinNodeBSTPaket(root);
    if (p == nullptr) {
        cout << "Tree paket kosong." << endl;
    } else {
        cout << "Paket termurah:" << endl;
        cout << "ID: " << p->paket->info.idPaket
             << " | Nama: " << p->paket->info.namaPaket
             << " | Harga: " << p->paket->info.harga
             << " | Durasi: " << p->paket->info.durasi << endl;
    }
}

void showTermahalBSTPaket(addressBSTPaket root) {
    /* I.S.: tree terdefinisi.
       F.S.: data paket dengan harga terbesar tertampil, atau pesan tree kosong jika tree kosong.*/
    addressBSTPaket p = findMaxNodeBSTPaket(root);
    if (p == nullptr) {
        cout << "Tree paket kosong." << endl;
    } else {
        cout << "Paket termahal:" << endl;
        cout << "ID: " << p->paket->info.idPaket
             << " | Nama: " << p->paket->info.namaPaket
             << " | Harga: " << p->paket->info.harga
             << " | Durasi: " << p->paket->info.durasi << endl;
    }
}

void showRangeHargaBSTPaket(addressBSTPaket root, int hargaMin, int hargaMax) {
    /* I.S.: batas bawah (hargaMin) dan batas atas (hargaMax) diberikan.
       F.S.: paket dalam rentang tertampil menaik berdasarkan harga.*/
    if (root != nullptr) {
        if (root->harga > hargaMin) {
            showRangeHargaBSTPaket(root->left, hargaMin, hargaMax);
        }
        if (root->harga >= hargaMin && root->harga <= hargaMax) {
            cout << "ID: " << root->paket->info.idPaket
                 << " | Nama: " << root->paket->info.namaPaket
                 << " | Harga: " << root->paket->info.harga
                 << " | Durasi: " << root->paket->info.durasi << endl;
        }
        if (root->harga <= hargaMax) {
            showRangeHargaBSTPaket(root->right, hargaMin, hargaMax);
        }
    }
}
