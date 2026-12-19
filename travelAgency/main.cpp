#include <iostream>
#include "paket.h"
#include "destinasi.h"
#include "relasi.h"
#include "bstPaket.h"
#include "bstDestinasi.h"

using namespace std;

bool bacaAngka(string pesan, int batasMin, int &nilai) {
    /* I.S. : pesan berisi teks permintaan input, batasMin adalah nilai terkecil yang diperbolehkan.
       F.S. : nilai berisi bilangan bulat valid yang dibaca dari cin dan >= batasMin, buffer input sudah dibersihkan.
              Fungsi mengembalikan true jika berhasil, false jika input habis (EOF). */
    bool valid = false;
    bool habis = false;
    while (!valid && !habis) {
        cout << pesan;
        cin >> nilai;
        if (cin.fail()) {
            if (cin.eof()) {
                habis = true;
            } else {
                cout << "Input harus berupa bilangan bulat. Silakan coba lagi." << endl;
            }
            cin.clear();
            cin.ignore(1000000, '\n');
        } else {
            cin.ignore(1000000, '\n');
            if (nilai < batasMin) {
                cout << "Nilai minimal adalah " << batasMin << ". Silakan coba lagi." << endl;
            } else {
                valid = true;
            }
        }
    }
    return valid;
}

void hapusPaketLengkap(ListPaket &LP, ListRelasi &LR, addressBSTPaket &rootP, string idPaket, bool &berhasil) {
    /* I.S. : Paket dengan idPaket tertentu mungkin ada di LP.
       F.S. : Jika paket ditemukan, semua relasinya diputus dan node BST-nya dihapus. Elemen paket dilepas dari LP
              dan didealokasi hanya jika node BST berhasil dihapus.
              berhasil bernilai true jika paket ditemukan dan seluruh penghapusan selesai, false jika idPaket
              tidak ditemukan atau penghapusan node BST gagal (elemen paket tetap berada di LP). */
    addressPaket P = findPaket(LP, idPaket);
    addressPaket terlepas = nullptr;
    bool berhasilBST = false;
    berhasil = false;
    if (P != nullptr) {
        disconnectAllByPaket(LR, P);
        deleteBSTPaket(rootP, P->info.harga, P, berhasilBST);
        if (berhasilBST) {
            deletePaket(LP, idPaket, terlepas);
            if (terlepas != nullptr) {
                dealokasiPaket(terlepas);
                berhasil = true;
            }
        }
    }
}

void hapusDestinasiLengkap(ListDestinasi &LD, ListRelasi &LR, addressBSTDestinasi &rootD, string idDestinasi, bool &berhasil) {
    /* I.S. : Destinasi dengan idDestinasi tertentu mungkin ada di LD.
       F.S. : Jika destinasi ditemukan, semua relasinya diputus dan node BST-nya dihapus. Elemen destinasi dilepas
              dari LD dan didealokasi hanya jika node BST berhasil dihapus.
              berhasil bernilai true jika destinasi ditemukan dan seluruh penghapusan selesai, false jika idDestinasi
              tidak ditemukan atau penghapusan node BST gagal (elemen destinasi tetap berada di LD). */
    addressDestinasi D = findDestinasi(LD, idDestinasi);
    addressDestinasi terlepas = nullptr;
    bool berhasilBST = false;
    berhasil = false;
    if (D != nullptr) {
        disconnectAllByDestinasi(LR, D);
        deleteBSTDestinasi(rootD, idDestinasi, berhasilBST);
        if (berhasilBST) {
            deleteDestinasi(LD, idDestinasi, terlepas);
            if (terlepas != nullptr) {
                dealokasiDestinasi(terlepas);
                berhasil = true;
            }
        }
    }
}

void tambahPaket(ListPaket &LP, addressBSTPaket &rootP, infotypePaket x, bool &berhasil) {
    /* I.S. : LP dan rootP terdefinisi, x berisi data paket yang akan ditambahkan.
       F.S. : Jika x.idPaket tidak kosong dan belum dipakai, paket dialokasikan, dimasukkan ke akhir LP,
              lalu node BST dengan key x.harga dimasukkan ke rootP, berhasil = true.
              Jika tidak, LP dan rootP tidak berubah dan berhasil = false. */
    berhasil = false;
    if (x.idPaket != "" && findPaket(LP, x.idPaket) == nullptr) {
        addressPaket P = alokasiPaket(x);
        if (P != nullptr) {
            insertLastPaket(LP, P);
            addressBSTPaket nodeBaru = alokasiNodeBSTPaket(x.harga, P);
            insertBSTPaket(rootP, nodeBaru);
            berhasil = true;
        }
    }
}

void tambahDestinasi(ListDestinasi &LD, addressBSTDestinasi &rootD, infotypeDestinasi x, bool &berhasil) {
    /* I.S. : LD dan rootD terdefinisi, x berisi data destinasi yang akan ditambahkan.
       F.S. : Jika x.idDestinasi tidak kosong dan belum dipakai, destinasi dialokasikan, dimasukkan ke awal LD,
              lalu node BST dengan key x.idDestinasi dimasukkan ke rootD, berhasil = true.
              Jika tidak, LD dan rootD tidak berubah dan berhasil = false. */
    berhasil = false;
    if (x.idDestinasi != "" && findDestinasi(LD, x.idDestinasi) == nullptr) {
        addressDestinasi D = alokasiDestinasi(x);
        if (D != nullptr) {
            insertFirstDestinasi(LD, D);
            addressBSTDestinasi nodeBaru = alokasiNodeBSTDestinasi(x.idDestinasi, D);
            insertBSTDestinasi(rootD, nodeBaru);
            berhasil = true;
        }
    }
}

void isiDataContoh(ListPaket &LP, ListDestinasi &LD, ListRelasi &LR, addressBSTPaket &rootP, addressBSTDestinasi &rootD) {
    /* I.S. : LP, LD, LR, rootP, dan rootD terdefinisi (boleh kosong atau sudah berisi).
       F.S. : Data contoh (4 paket dengan harga kembar, 5 destinasi, 6 relasi) ditambahkan melalui
              tambahPaket, tambahDestinasi, dan connectRelasi. Data dengan ID yang sudah ada dilewati.
              Jumlah data yang benar-benar baru ditambahkan dicetak ke layar. */
    infotypePaket dataP[4] = {
        {"PK01", "Paket Bali Hemat", 3500000, 3},
        {"PK02", "Paket Jogja Budaya", 2500000, 4},
        {"PK03", "Paket Lombok Santai", 3500000, 3},
        {"PK04", "Paket Bandung Akhir Pekan", 1500000, 2}
    };
    infotypeDestinasi dataD[5] = {
        {"D03", "Keraton Yogyakarta", "Yogyakarta", "Budaya"},
        {"D01", "Pantai Kuta", "Badung", "Pantai"},
        {"D05", "Kawah Putih", "Bandung", "Alam"},
        {"D02", "Candi Borobudur", "Magelang", "Sejarah"},
        {"D04", "Pantai Senggigi", "Lombok Barat", "Pantai"}
    };
    string relP[6] = {"PK01", "PK01", "PK02", "PK02", "PK03", "PK03"};
    string relD[6] = {"D01", "D03", "D02", "D03", "D01", "D04"};
    int jumlahP = 0;
    int jumlahD = 0;
    int jumlahR = 0;
    bool berhasil = false;
    int i;

    for (i = 0; i < 4; i++) {
        tambahPaket(LP, rootP, dataP[i], berhasil);
        if (berhasil) {
            jumlahP++;
        }
    }
    for (i = 0; i < 5; i++) {
        tambahDestinasi(LD, rootD, dataD[i], berhasil);
        if (berhasil) {
            jumlahD++;
        }
    }
    for (i = 0; i < 6; i++) {
        addressPaket P = findPaket(LP, relP[i]);
        addressDestinasi D = findDestinasi(LD, relD[i]);
        if (P != nullptr && D != nullptr) {
            connectRelasi(LR, P, D, berhasil);
            if (berhasil) {
                jumlahR++;
            }
        }
    }
    cout << "Data contoh ditambahkan: " << jumlahP << " paket, " << jumlahD
         << " destinasi, " << jumlahR << " relasi." << endl;
}

void bersihkanSemua(ListPaket &LP, ListDestinasi &LD, ListRelasi &LR, addressBSTPaket &rootP, addressBSTDestinasi &rootD) {
    /* I.S. : struktur data terdefinisi, mungkin berisi data.
       F.S. : semua relasi, node BST, dan elemen list telah didealokasi dan semua struktur kosong. */
    addressRelasi R = nullptr;
    addressPaket P = nullptr;
    addressDestinasi D = nullptr;
    bool berhasilBST = false;

    while (!isEmptyRelasi(LR)) {
        deleteFirstRelasi(LR, R);
        dealokasiRelasi(R);
    }
    while (rootP != nullptr) {
        deleteBSTPaket(rootP, rootP->harga, rootP->paket, berhasilBST);
    }
    while (rootD != nullptr) {
        deleteBSTDestinasi(rootD, rootD->idDestinasi, berhasilBST);
    }
    while (!isEmptyPaket(LP)) {
        deleteFirstPaket(LP, P);
        dealokasiPaket(P);
    }
    while (!isEmptyDestinasi(LD)) {
        deleteFirstDestinasi(LD, D);
        dealokasiDestinasi(D);
    }
}

int main() {
    /* I.S. : Program dimulai, belum ada data.
       F.S. : Data contoh dimuat, menu dijalankan berulang sampai pengguna memilih keluar (0),
              lalu semua relasi, node BST, dan elemen list didealokasi. */
    ListPaket LP;
    ListDestinasi LD;
    ListRelasi LR;
    addressBSTPaket rootP;
    addressBSTDestinasi rootD;

    // Penanda state menu
    const int stUtama = 0;
    const int stPaket = 1;
    const int stTampilPaket = 2;
    const int stHargaPaket = 3;
    const int stDestinasi = 4;
    const int stCariDestinasi = 5;
    const int stTampilDestinasi = 6;
    const int stRelasi = 7;

    int menuAktif = stUtama;
    int maksPilihan = 0;
    bool selesai = false;
    int pilihan = 0;
    bool inputOk = false;
    bool berhasil = false;

    createListPaket(LP);
    createListDestinasi(LD);
    createListRelasi(LR);
    createBSTPaket(rootP);
    createBSTDestinasi(rootD);

    // ---- DATA CONTOH ----
    isiDataContoh(LP, LD, LR, rootP, rootD);

    while (!selesai) {
        // ---- TAMPILAN MENU PER STATE ----
        cout << endl;
        if (menuAktif == stUtama) {
            cout << "=== TRAVEL AGENCY ===" << endl;
            cout << "1. Paket Wisata" << endl;
            cout << "2. Destinasi" << endl;
            cout << "3. Relasi" << endl;
            cout << "0. Keluar" << endl;
            maksPilihan = 3;
        } else if (menuAktif == stPaket) {
            cout << "=== MENU PAKET WISATA ===" << endl;
            cout << "1. Tambah paket" << endl;
            cout << "2. Hapus paket" << endl;
            cout << "3. Cari paket (berdasarkan ID)" << endl;
            cout << "4. Tampil paket" << endl;
            cout << "5. Cari paket berdasarkan harga (BST)" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 5;
        } else if (menuAktif == stTampilPaket) {
            cout << "=== TAMPIL PAKET ===" << endl;
            cout << "1. Urutan list" << endl;
            cout << "2. Terurut harga (BST)" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 2;
        } else if (menuAktif == stHargaPaket) {
            cout << "=== HARGA PAKET ===" << endl;
            cout << "1. Paket termurah" << endl;
            cout << "2. Paket termahal" << endl;
            cout << "3. Paket dalam rentang harga" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 3;
        } else if (menuAktif == stDestinasi) {
            cout << "=== MENU DESTINASI ===" << endl;
            cout << "1. Tambah destinasi" << endl;
            cout << "2. Hapus destinasi" << endl;
            cout << "3. Cari destinasi" << endl;
            cout << "4. Tampil destinasi" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 4;
        } else if (menuAktif == stCariDestinasi) {
            cout << "=== CARI DESTINASI ===" << endl;
            cout << "1. Lewat list" << endl;
            cout << "2. Lewat BST" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 2;
        } else if (menuAktif == stTampilDestinasi) {
            cout << "=== TAMPIL DESTINASI ===" << endl;
            cout << "1. Urutan list" << endl;
            cout << "2. Terurut ID (BST)" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 2;
        } else if (menuAktif == stRelasi) {
            cout << "=== MENU RELASI ===" << endl;
            cout << "1. Hubungkan paket dan destinasi (connect)" << endl;
            cout << "2. Putuskan hubungan (disconnect)" << endl;
            cout << "3. Tampilkan destinasi milik satu paket" << endl;
            cout << "4. Tampilkan paket yang memuat satu destinasi" << endl;
            cout << "5. Jumlah destinasi per paket" << endl;
            cout << "0. Kembali" << endl;
            maksPilihan = 5;
        }

        // ---- PEMBACAAN PILIHAN ----
        inputOk = bacaAngka("Pilih menu: ", 0, pilihan);
        if (!inputOk) {
            pilihan = 0;
        }
        cout << endl;

        // ---- MENU UTAMA ----
        if (menuAktif == stUtama && pilihan == 0) {
            selesai = true;
            cout << "Program selesai." << endl;
        } else if (menuAktif == stUtama && pilihan == 1) {
            menuAktif = stPaket;
        } else if (menuAktif == stUtama && pilihan == 2) {
            menuAktif = stDestinasi;
        } else if (menuAktif == stUtama && pilihan == 3) {
            menuAktif = stRelasi;

        // ---- PAKET WISATA ----
        } else if (menuAktif == stPaket && pilihan == 0) {
            menuAktif = stUtama;
        } else if (menuAktif == stPaket && pilihan == 1) {
            infotypePaket x;
            cout << "ID Paket      : ";
            getline(cin, x.idPaket);
            cout << "Nama Paket    : ";
            getline(cin, x.namaPaket);
            inputOk = bacaAngka("Harga         : ", 1, x.harga);
            if (inputOk) {
                inputOk = bacaAngka("Durasi (hari) : ", 1, x.durasi);
            }
            if (inputOk) {
                tambahPaket(LP, rootP, x, berhasil);
                if (berhasil) {
                    cout << "Paket berhasil ditambahkan." << endl;
                } else {
                    cout << "Gagal: ID paket kosong atau sudah dipakai." << endl;
                }
            } else {
                cout << "Input dibatalkan." << endl;
            }
        } else if (menuAktif == stPaket && pilihan == 2) {
            string id;
            cout << "ID Paket yang dihapus : ";
            getline(cin, id);
            hapusPaketLengkap(LP, LR, rootP, id, berhasil);
            if (berhasil) {
                cout << "Paket beserta relasi dan node BST-nya berhasil dihapus." << endl;
            } else if (findPaket(LP, id) != nullptr) {
                cout << "Gagal menghapus paket dengan ID " << id << ": node BST tidak ditemukan, paket tidak dihapus dari list." << endl;
            } else {
                cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
            }
        } else if (menuAktif == stPaket && pilihan == 3) {
            string id;
            cout << "ID Paket yang dicari : ";
            getline(cin, id);
            addressPaket P = findPaket(LP, id);
            if (P != nullptr) {
                cout << "ID Paket   : " << P->info.idPaket << endl;
                cout << "Nama Paket : " << P->info.namaPaket << endl;
                cout << "Harga      : " << P->info.harga << endl;
                cout << "Durasi     : " << P->info.durasi << " hari" << endl;
            } else {
                cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
            }
        } else if (menuAktif == stPaket && pilihan == 4) {
            menuAktif = stTampilPaket;
        } else if (menuAktif == stPaket && pilihan == 5) {
            menuAktif = stHargaPaket;

        // ---- TAMPIL PAKET ----
        } else if (menuAktif == stTampilPaket && pilihan == 0) {
            menuAktif = stPaket;
        } else if (menuAktif == stTampilPaket && pilihan == 1) {
            if (isEmptyPaket(LP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                showPaket(LP);
            }
        } else if (menuAktif == stTampilPaket && pilihan == 2) {
            if (isEmptyBSTPaket(rootP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                cout << "Paket terurut berdasarkan harga:" << endl;
                inorderBSTPaket(rootP);
            }

        // ---- HARGA PAKET ----
        } else if (menuAktif == stHargaPaket && pilihan == 0) {
            menuAktif = stPaket;
        } else if (menuAktif == stHargaPaket && pilihan == 1) {
            if (isEmptyBSTPaket(rootP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                addressBSTPaket nodeMin = findMinNodeBSTPaket(rootP);
                cout << "Paket termurah:" << endl;
                showRangeHargaBSTPaket(rootP, nodeMin->harga, nodeMin->harga);
            }
        } else if (menuAktif == stHargaPaket && pilihan == 2) {
            if (isEmptyBSTPaket(rootP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                addressBSTPaket nodeMax = findMaxNodeBSTPaket(rootP);
                cout << "Paket termahal:" << endl;
                showRangeHargaBSTPaket(rootP, nodeMax->harga, nodeMax->harga);
            }
        } else if (menuAktif == stHargaPaket && pilihan == 3) {
            int hargaMin = 0;
            int hargaMax = 0;
            bool rentangValid = false;
            if (isEmptyBSTPaket(rootP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                inputOk = true;
                while (inputOk && !rentangValid) {
                    inputOk = bacaAngka("Harga minimum : ", 0, hargaMin);
                    if (inputOk) {
                        inputOk = bacaAngka("Harga maksimum: ", 0, hargaMax);
                    }
                    if (inputOk) {
                        if (hargaMin > hargaMax) {
                            cout << "Harga minimum tidak boleh lebih besar dari harga maksimum. Silakan masukkan ulang." << endl;
                        } else {
                            rentangValid = true;
                        }
                    }
                }
                if (rentangValid) {
                    // Cari node dengan harga terkecil yang >= hargaMin untuk mengetahui apakah rentang berisi paket
                    addressBSTPaket telusur = rootP;
                    addressBSTPaket kandidat = nullptr;
                    while (telusur != nullptr) {
                        if (telusur->harga >= hargaMin) {
                            kandidat = telusur;
                            telusur = telusur->left;
                        } else {
                            telusur = telusur->right;
                        }
                    }
                    if (kandidat != nullptr && kandidat->harga <= hargaMax) {
                        cout << "Paket dengan harga " << hargaMin << " sampai " << hargaMax << ":" << endl;
                        showRangeHargaBSTPaket(rootP, hargaMin, hargaMax);
                    } else {
                        cout << "Tidak ada paket pada rentang harga tersebut." << endl;
                    }
                } else {
                    cout << "Input dibatalkan." << endl;
                }
            }

        // ---- DESTINASI ----
        } else if (menuAktif == stDestinasi && pilihan == 0) {
            menuAktif = stUtama;
        } else if (menuAktif == stDestinasi && pilihan == 1) {
            infotypeDestinasi x;
            cout << "ID Destinasi   : ";
            getline(cin, x.idDestinasi);
            cout << "Nama Destinasi : ";
            getline(cin, x.namaDestinasi);
            cout << "Kota           : ";
            getline(cin, x.kota);
            cout << "Kategori       : ";
            getline(cin, x.kategori);
            tambahDestinasi(LD, rootD, x, berhasil);
            if (berhasil) {
                cout << "Destinasi berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal: ID destinasi kosong atau sudah dipakai." << endl;
            }
        } else if (menuAktif == stDestinasi && pilihan == 2) {
            string id;
            cout << "ID Destinasi yang dihapus : ";
            getline(cin, id);
            hapusDestinasiLengkap(LD, LR, rootD, id, berhasil);
            if (berhasil) {
                cout << "Destinasi beserta relasi dan node BST-nya berhasil dihapus." << endl;
            } else if (findDestinasi(LD, id) != nullptr) {
                cout << "Gagal menghapus destinasi dengan ID " << id << ": node BST tidak ditemukan, destinasi tidak dihapus dari list." << endl;
            } else {
                cout << "Destinasi dengan ID " << id << " tidak ditemukan." << endl;
            }
        } else if (menuAktif == stDestinasi && pilihan == 3) {
            menuAktif = stCariDestinasi;
        } else if (menuAktif == stDestinasi && pilihan == 4) {
            menuAktif = stTampilDestinasi;

        // ---- CARI DESTINASI ----
        } else if (menuAktif == stCariDestinasi && pilihan == 0) {
            menuAktif = stDestinasi;
        } else if (menuAktif == stCariDestinasi && pilihan == 1) {
            string id;
            cout << "ID Destinasi yang dicari : ";
            getline(cin, id);
            addressDestinasi D = findDestinasi(LD, id);
            if (D != nullptr) {
                cout << "ID Destinasi   : " << D->info.idDestinasi << endl;
                cout << "Nama Destinasi : " << D->info.namaDestinasi << endl;
                cout << "Kota           : " << D->info.kota << endl;
                cout << "Kategori       : " << D->info.kategori << endl;
            } else {
                cout << "Destinasi dengan ID " << id << " tidak ditemukan." << endl;
            }
        } else if (menuAktif == stCariDestinasi && pilihan == 2) {
            string id;
            cout << "ID Destinasi yang dicari (BST) : ";
            getline(cin, id);
            addressBSTDestinasi nodeD = searchBSTDestinasi(rootD, id);
            if (nodeD != nullptr) {
                cout << "ID Destinasi   : " << nodeD->destinasi->info.idDestinasi << endl;
                cout << "Nama Destinasi : " << nodeD->destinasi->info.namaDestinasi << endl;
                cout << "Kota           : " << nodeD->destinasi->info.kota << endl;
                cout << "Kategori       : " << nodeD->destinasi->info.kategori << endl;
            } else {
                cout << "Destinasi dengan ID " << id << " tidak ditemukan di BST." << endl;
            }

        // ---- TAMPIL DESTINASI ----
        } else if (menuAktif == stTampilDestinasi && pilihan == 0) {
            menuAktif = stDestinasi;
        } else if (menuAktif == stTampilDestinasi && pilihan == 1) {
            if (isEmptyDestinasi(LD)) {
                cout << "Belum ada data destinasi." << endl;
            } else {
                showDestinasi(LD);
            }
        } else if (menuAktif == stTampilDestinasi && pilihan == 2) {
            if (isEmptyBSTDestinasi(rootD)) {
                cout << "Belum ada data destinasi." << endl;
            } else {
                cout << "Destinasi terurut berdasarkan ID:" << endl;
                inorderBSTDestinasi(rootD);
            }

        // ---- RELASI ----
        } else if (menuAktif == stRelasi && pilihan == 0) {
            menuAktif = stUtama;
        } else if (menuAktif == stRelasi && pilihan == 1) {
            string idPaket;
            string idDestinasi;
            cout << "ID Paket     : ";
            getline(cin, idPaket);
            cout << "ID Destinasi : ";
            getline(cin, idDestinasi);
            addressPaket P = findPaket(LP, idPaket);
            addressDestinasi D = findDestinasi(LD, idDestinasi);
            if (P == nullptr) {
                cout << "Paket dengan ID " << idPaket << " tidak ditemukan." << endl;
            }
            if (D == nullptr) {
                cout << "Destinasi dengan ID " << idDestinasi << " tidak ditemukan." << endl;
            }
            if (P != nullptr && D != nullptr) {
                connectRelasi(LR, P, D, berhasil);
                if (berhasil) {
                    cout << "Relasi berhasil dibuat: " << P->info.namaPaket << " <-> " << D->info.namaDestinasi << endl;
                } else {
                    cout << "Relasi gagal dibuat (kemungkinan relasi tersebut sudah ada)." << endl;
                }
            }
        } else if (menuAktif == stRelasi && pilihan == 2) {
            string idPaket;
            string idDestinasi;
            cout << "ID Paket     : ";
            getline(cin, idPaket);
            cout << "ID Destinasi : ";
            getline(cin, idDestinasi);
            addressPaket P = findPaket(LP, idPaket);
            addressDestinasi D = findDestinasi(LD, idDestinasi);
            if (P == nullptr) {
                cout << "Paket dengan ID " << idPaket << " tidak ditemukan." << endl;
            }
            if (D == nullptr) {
                cout << "Destinasi dengan ID " << idDestinasi << " tidak ditemukan." << endl;
            }
            if (P != nullptr && D != nullptr) {
                disconnectRelasi(LR, P, D, berhasil);
                if (berhasil) {
                    cout << "Relasi berhasil diputus: " << P->info.namaPaket << " <-> " << D->info.namaDestinasi << endl;
                } else {
                    cout << "Relasi antara paket dan destinasi tersebut tidak ditemukan." << endl;
                }
            }
        } else if (menuAktif == stRelasi && pilihan == 3) {
            string id;
            cout << "ID Paket : ";
            getline(cin, id);
            addressPaket P = findPaket(LP, id);
            if (P == nullptr) {
                cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
            } else if (countDestinasiByPaket(LR, P) == 0) {
                cout << "Paket " << P->info.namaPaket << " belum memiliki destinasi." << endl;
            } else {
                cout << "Destinasi pada paket " << P->info.namaPaket << ":" << endl;
                showDestinasiByPaket(LR, P);
            }
        } else if (menuAktif == stRelasi && pilihan == 4) {
            string id;
            cout << "ID Destinasi : ";
            getline(cin, id);
            addressDestinasi D = findDestinasi(LD, id);
            if (D == nullptr) {
                cout << "Destinasi dengan ID " << id << " tidak ditemukan." << endl;
            } else {
                cout << "Paket yang memuat destinasi " << D->info.namaDestinasi << ":" << endl;
                showPaketByDestinasi(LR, D);
            }
        } else if (menuAktif == stRelasi && pilihan == 5) {
            if (isEmptyPaket(LP)) {
                cout << "Belum ada data paket." << endl;
            } else {
                addressPaket P = LP.First;
                while (P != nullptr) {
                    cout << P->info.idPaket << " - " << P->info.namaPaket << " : "
                         << countDestinasiByPaket(LR, P) << " destinasi" << endl;
                    P = P->next;
                }
            }

        // ---- PILIHAN TIDAK VALID ----
        } else {
            cout << "Pilihan tidak valid. Silakan pilih 0 sampai " << maksPilihan << "." << endl;
        }
    }

    // ---- PEMBERSIHAN SAAT KELUAR ----
    bersihkanSemua(LP, LD, LR, rootP, rootD);

    return 0;
}
