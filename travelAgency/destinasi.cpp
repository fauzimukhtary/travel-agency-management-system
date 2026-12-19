#include "destinasi.h"

void createListDestinasi(ListDestinasi &L) {
    /* I.S.: list destinasi L belum terdefinisi.
       F.S.: list destinasi L kosong, First bernilai nullptr.*/
    L.First = nullptr;
}

addressDestinasi alokasiDestinasi(infotypeDestinasi x) {
    /* I.S.: data destinasi x terdefinisi.
       F.S.: elemen baru berisi x dialokasikan dan alamatnya dikembalikan, next bernilai nullptr.*/
    addressDestinasi P = new elmDestinasi;
    P->info = x;
    P->next = nullptr;
    return P;
}

void dealokasiDestinasi(addressDestinasi &P) {
    /* I.S.: elemen destinasi P terdefinisi dan sudah terlepas dari list.
       F.S.: memori elemen P dibebaskan dan P bernilai nullptr.*/
    delete P;
    P = nullptr;
}

bool isEmptyDestinasi(ListDestinasi L) {
    /* I.S.: list destinasi L terdefinisi.
       F.S.: mengembalikan true jika list kosong (First bernilai nullptr), false jika tidak.*/

    // I.S.: .
    // F.S.: .
    return L.First == nullptr;
}

void insertFirstDestinasi(ListDestinasi &L, addressDestinasi P) {
    /* I.S.: list destinasi terdefinisi (L), elemen P sudah dialokasikan.
       F.S.: elemen baru (P) menjadi elemen pertama.*/
    P->next = L.First;
    L.First = P;
}

void deleteFirstDestinasi(ListDestinasi &L, addressDestinasi &P) {
    /* I.S.: list destinasi L terdefinisi, mungkin kosong.
       F.S.: jika list tidak kosong, elemen pertama dilepas dari list dan ditunjuk P;
             jika kosong, P bernilai nullptr.*/
    P = nullptr;
    if (!isEmptyDestinasi(L)) {
        P = L.First;
        L.First = P->next;
        P->next = nullptr;
    }
}

void deleteLastDestinasi(ListDestinasi &L, addressDestinasi &P) {
    /* I.S.: list destinasi L terdefinisi, mungkin kosong.
       F.S.: jika list tidak kosong, elemen terakhir dilepas dari list dan ditunjuk P;
             jika kosong, P bernilai nullptr.*/
    P = nullptr;
    if (!isEmptyDestinasi(L)) {
        if (L.First->next == nullptr) {
            deleteFirstDestinasi(L, P);
        } else {
            addressDestinasi Prec = L.First;
            while (Prec->next->next != nullptr) {
                Prec = Prec->next;
            }
            deleteAfterDestinasi(L, Prec, P);
        }
    }
}

void deleteAfterDestinasi(ListDestinasi &L, addressDestinasi Prec, addressDestinasi &P) {
    /* I.S.: list destinasi L terdefinisi, Prec adalah elemen dalam list.
       F.S.: jika Prec dan Prec->next ada, elemen setelah Prec dilepas dari list dan ditunjuk P;
             jika tidak, P bernilai nullptr.*/
    P = nullptr;
    if (Prec != nullptr && Prec->next != nullptr) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = nullptr;
    }
}

void deleteDestinasi(ListDestinasi &L, string idDestinasi, addressDestinasi &P) {
    /* I.S.: destinasi dengan idDestinasi tertentu mungkin ada.
       F.S.: elemen destinasi dengan idDestinasi tersebut dilepas dari list dan ditunjuk D (nullptr jika tidak ada);
             relasi dan node BST dibersihkan terlebih dahulu oleh pemanggil.*/
    addressDestinasi Q = L.First;
    addressDestinasi Prec = nullptr;
    bool found = false;
    while (Q != nullptr && !found) {
        if (Q->info.idDestinasi == idDestinasi) {
            found = true;
        } else {
            Prec = Q;
            Q = Q->next;
        }
    }
    if (!found) {
        P = nullptr;
    } else if (Prec == nullptr) {
        deleteFirstDestinasi(L, P);
    } else {
        deleteAfterDestinasi(L, Prec, P);
    }
}

addressDestinasi findDestinasi(ListDestinasi L, string idDestinasi) {
    /* I.S.: list terdefinisi.
       F.S.: alamat destinasi dengan idDestinasi dikembalikan atau nullptr.*/
    addressDestinasi Q = L.First;
    bool found = false;
    while (Q != nullptr && !found) {
        if (Q->info.idDestinasi == idDestinasi) {
            found = true;
        } else {
            Q = Q->next;
        }
    }
    return Q;
}

void showDestinasi(ListDestinasi L) {
    /* I.S.: list terdefinisi.
       F.S.: data destinasi tertampil.*/
    if (isEmptyDestinasi(L)) {
        cout << "List destinasi kosong." << endl;
    } else {
        addressDestinasi Q = L.First;
        int no = 1;
        while (Q != nullptr) {
            cout << "----------------------------------------" << endl;
            cout << "Nomor    : " << no << endl;
            cout << "ID       : " << Q->info.idDestinasi << endl;
            cout << "Nama     : " << Q->info.namaDestinasi << endl;
            cout << "Kota     : " << Q->info.kota << endl;
            cout << "Kategori : " << Q->info.kategori << endl;
            Q = Q->next;
            no++;
        }
        cout << "----------------------------------------" << endl;
    }
}

int countDestinasi(ListDestinasi L) {
    /* I.S.: list terdefinisi.
       F.S.: jumlah elemen destinasi dalam list dikembalikan (0 jika kosong).*/
    int n = 0;
    addressDestinasi Q = L.First;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}
