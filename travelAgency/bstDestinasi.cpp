#include "bstDestinasi.h"

void createBSTDestinasi(addressBSTDestinasi &root) {
    /* I.S.: root terdefinisi (belum tentu berisi).
       F.S.: root bernilai nullptr, tree kosong. */
    root = nullptr;
}

addressBSTDestinasi alokasiNodeBSTDestinasi(string idDestinasi, addressDestinasi pDestinasi) {
    /* I.S.: idDestinasi dan pDestinasi terdefinisi.
       F.S.: mengembalikan alamat node baru berisi idDestinasi dan pDestinasi
             dengan left dan right bernilai nullptr. */
    addressBSTDestinasi P = new nodeBSTDestinasi;
    P->idDestinasi = idDestinasi;
    P->destinasi = pDestinasi;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasiNodeBSTDestinasi(addressBSTDestinasi &P) {
    /* I.S.: P terdefinisi dan menunjuk ke sebuah node BST.
       F.S.: node yang ditunjuk P dibebaskan dari memori dan P bernilai nullptr.
             Elemen list Destinasi yang ditunjuk node tidak ikut dihapus. */
    delete P;
    P = nullptr;
}

bool isEmptyBSTDestinasi(addressBSTDestinasi root) {
    /* I.S.: tree terdefinisi.
       F.S.: mengembalikan true jika tree kosong (root = nullptr), selain itu false. */
    return root == nullptr;
}

void insertBSTDestinasi(addressBSTDestinasi &root, addressBSTDestinasi P) {
    /* I.S.: tree terdefinisi, P adalah node baru dengan left dan right nullptr.
       F.S.: node ditambahkan pada posisi yang sesuai menurut idDestinasi.
             Jika idDestinasi sudah ada di tree, tree tidak berubah. */
    if (root == nullptr) {
        root = P;
    } else if (P->idDestinasi < root->idDestinasi) {
        insertBSTDestinasi(root->left, P);
    } else if (P->idDestinasi > root->idDestinasi) {
        insertBSTDestinasi(root->right, P);
    }
}

addressBSTDestinasi searchBSTDestinasi(addressBSTDestinasi root, string idDestinasi) {
    /* I.S.: tree terdefinisi, idDestinasi terdefinisi.
       F.S.: node ditemukan dan alamatnya dikembalikan,
             atau mengembalikan nullptr jika idDestinasi tidak ada di tree. */
    addressBSTDestinasi hasil;
    if (root == nullptr) {
        hasil = nullptr;
    } else if (idDestinasi == root->idDestinasi) {
        hasil = root;
    } else if (idDestinasi < root->idDestinasi) {
        hasil = searchBSTDestinasi(root->left, idDestinasi);
    } else {
        hasil = searchBSTDestinasi(root->right, idDestinasi);
    }
    return hasil;
}

addressBSTDestinasi findMinNodeBSTDestinasi(addressBSTDestinasi root) {
    /* I.S.: tree (atau subtree) terdefinisi.
       F.S.: mengembalikan alamat node dengan idDestinasi terkecil (paling kiri),
             atau nullptr jika tree kosong. */
    addressBSTDestinasi P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

void deleteBSTDestinasi(addressBSTDestinasi &root, string idDestinasi, bool &berhasil) {
    /* I.S.: tree terdefinisi, idDestinasi terdefinisi.
       F.S.: node target tidak ada lagi dan struktur BST tetap valid.
             berhasil bernilai true jika idDestinasi ditemukan dan dihapus,
             false jika tidak ditemukan. */
    addressBSTDestinasi hapus;
    addressBSTDestinasi minNode;
    addressBSTDestinasi parent;
    if (root == nullptr) {
        berhasil = false;
    } else if (idDestinasi < root->idDestinasi) {
        deleteBSTDestinasi(root->left, idDestinasi, berhasil);
    } else if (idDestinasi > root->idDestinasi) {
        deleteBSTDestinasi(root->right, idDestinasi, berhasil);
    } else {
        berhasil = true;
        if (root->left == nullptr && root->right == nullptr) {
            dealokasiNodeBSTDestinasi(root);
        } else if (root->left == nullptr) {
            hapus = root;
            root = root->right;
            dealokasiNodeBSTDestinasi(hapus);
        } else if (root->right == nullptr) {
            hapus = root;
            root = root->left;
            dealokasiNodeBSTDestinasi(hapus);
        } else {
            minNode = findMinNodeBSTDestinasi(root->right);
            if (root->right == minNode) {
                root->right = minNode->right;
            } else {
                parent = root->right;
                while (parent->left != minNode) {
                    parent = parent->left;
                }
                parent->left = minNode->right;
            }
            root->idDestinasi = minNode->idDestinasi;
            root->destinasi = minNode->destinasi;
            dealokasiNodeBSTDestinasi(minNode);
        }
    }
}

void inorderBSTDestinasi(addressBSTDestinasi root) {
    /* I.S.: tree terdefinisi.
       F.S.: seluruh node tertampil menaik menurut idDestinasi
             (id, nama, kota, kategori dibaca lewat pointer destinasi).
             Jika tree kosong, tampil pesan bahwa tree kosong. */
    if (root == nullptr) {
        cout << "BST Destinasi kosong." << endl;
    } else {
        if (root->left != nullptr) {
            inorderBSTDestinasi(root->left);
        }
        cout << root->destinasi->info.idDestinasi << " | "
             << root->destinasi->info.namaDestinasi << " | "
             << root->destinasi->info.kota << " | "
             << root->destinasi->info.kategori << endl;
        if (root->right != nullptr) {
            inorderBSTDestinasi(root->right);
        }
    }
}
