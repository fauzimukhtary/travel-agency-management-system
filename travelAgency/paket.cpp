#include "paket.h"

void createListPaket(ListPaket &L) {
    /* I.S.: list paket L belum terdefinisi.
       F.S.: list paket L kosong, First dan Last bernilai nullptr. */
    L.First = nullptr;
    L.Last = nullptr;
}

addressPaket alokasiPaket(infotypePaket x) {
    /* I.S.: data paket x terdefinisi.
       F.S.: elemen baru berisi x dialokasikan dan alamatnya dikembalikan, next dan prev bernilai nullptr. */
    addressPaket P = new elmPaket;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasiPaket(addressPaket &P) {
    /* I.S.: elemen paket P terdefinisi dan sudah terlepas dari list.
       F.S.: memori elemen P dibebaskan dan P bernilai nullptr. */
    delete P;
    P = nullptr;
}

bool isEmptyPaket(ListPaket L) {
    /* I.S.: list paket L terdefinisi.
       F.S.: mengembalikan true jika list kosong (First bernilai nullptr), false jika tidak. */
    return L.First == nullptr;
}

void insertLastPaket(ListPaket &L, addressPaket P) {
    /* I.S.: list paket terdefinisi (L), elemen P sudah dialokasikan.
       F.S.: elemen baru (P) menjadi Last. */
    if (isEmptyPaket(L)) {
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void deleteFirstPaket(ListPaket &L, addressPaket &P) {
    /* I.S.: list paket L terdefinisi, mungkin kosong.
       F.S.: jika list tidak kosong, elemen pertama dilepas dari list dan ditunjuk P;
             jika kosong, P bernilai nullptr. */
    P = nullptr;
    if (!isEmptyPaket(L)) {
        P = L.First;
        if (L.First == L.Last) {
            L.First = nullptr;
            L.Last = nullptr;
        } else {
            L.First = P->next;
            L.First->prev = nullptr;
            P->next = nullptr;
        }
    }
}

void deleteLastPaket(ListPaket &L, addressPaket &P) {
    /* I.S.: list paket L terdefinisi, mungkin kosong.
       F.S.: jika list tidak kosong, elemen terakhir dilepas dari list dan ditunjuk P;
             jika kosong, P bernilai nullptr. */
    P = nullptr;
    if (!isEmptyPaket(L)) {
        P = L.Last;
        if (L.First == L.Last) {
            L.First = nullptr;
            L.Last = nullptr;
        } else {
            L.Last = P->prev;
            L.Last->next = nullptr;
            P->prev = nullptr;
        }
    }
}

void deleteAfterPaket(ListPaket &L, addressPaket Prec, addressPaket &P) {
    /* I.S.: list paket L terdefinisi, Prec adalah elemen dalam list.
       F.S.: jika Prec dan Prec->next ada, elemen setelah Prec dilepas dari list dan ditunjuk P;
             jika tidak, P bernilai nullptr. */
    P = nullptr;
    if (Prec != nullptr && Prec->next != nullptr) {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != nullptr) {
            P->next->prev = Prec;
        } else {
            L.Last = Prec;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deletePaket(ListPaket &L, string idPaket, addressPaket &P) {
    /* I.S.: paket dengan idPaket tertentu mungkin ada.
       F.S.: elemen paket dengan idPaket tersebut dilepas dari list dan ditunjuk P (nullptr jika tidak ada);
             relasi dan node BST dibersihkan terlebih dahulu oleh pemanggil. */
    addressPaket Q = findPaket(L, idPaket);
    if (Q == nullptr) {
        P = nullptr;
    } else if (Q == L.First) {
        deleteFirstPaket(L, P);
    } else if (Q == L.Last) {
        deleteLastPaket(L, P);
    } else {
        deleteAfterPaket(L, Q->prev, P);
    }
}

addressPaket findPaket(ListPaket L, string idPaket) {
    /* I.S.: list terdefinisi.
       F.S.: alamat paket dengan idPaket dikembalikan atau nullptr. */
    addressPaket Q = L.First;
    bool found = false;
    while (Q != nullptr && !found) {
        if (Q->info.idPaket == idPaket) {
            found = true;
        } else {
            Q = Q->next;
        }
    }
    return Q;
}

void showPaket(ListPaket L) {
    /* I.S.: list terdefinisi.
       F.S.: data paket tertampil. */
    if (isEmptyPaket(L)) {
        cout << "List paket kosong." << endl;
    } else {
        addressPaket Q = L.First;
        int no = 1;
        while (Q != nullptr) {
            cout << "----------------------------------------" << endl;
            cout << "Nomor  : " << no << endl;
            cout << "ID     : " << Q->info.idPaket << endl;
            cout << "Nama   : " << Q->info.namaPaket << endl;
            cout << "Harga  : " << Q->info.harga << endl;
            cout << "Durasi : " << Q->info.durasi << endl;
            Q = Q->next;
            no++;
        }
        cout << "----------------------------------------" << endl;
    }
}

int countPaket(ListPaket L) {
    /* I.S.: list terdefinisi.
       F.S.: jumlah elemen paket dalam list dikembalikan (0 jika kosong). */
    int n = 0;
    addressPaket Q = L.First;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}
