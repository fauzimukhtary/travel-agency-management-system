#include "paket.h"

void createList(ListPaket &L) {
    L.First = nullptr;
    L.Last = nullptr;
}

address alokasi(infotype x) {
    address P = new elmPaket;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = nullptr;
}

bool isEmpty(ListPaket L) {
    return L.First == nullptr;
}

void insertLast(ListPaket &L, address P) {
    P->next = nullptr;
    if (isEmpty(L)) {
        P->prev = nullptr;
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void deleteFirst(ListPaket &L, address &P) {
    if (isEmpty(L)) {
        P = nullptr;
    } else {
        P = L.First;
        if (L.First == L.Last) {
            L.First = nullptr;
            L.Last = nullptr;
        } else {
            L.First = P->next;
            L.First->prev = nullptr;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteLast(ListPaket &L, address &P) {
    if (isEmpty(L)) {
        P = nullptr;
    } else {
        P = L.Last;
        if (L.First == L.Last) {
            L.First = nullptr;
            L.Last = nullptr;
        } else {
            L.Last = P->prev;
            L.Last->next = nullptr;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfter(ListPaket &L, address Prec, address &P) {
    if (Prec == nullptr || Prec->next == nullptr) {
        P = nullptr;
    } else {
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

void deletePaket(ListPaket &L, string idPaket, address &P) {
    address target = findPaket(L, idPaket);
    address pendahulu = nullptr;

    if (target == nullptr) {
        P = nullptr;
    } else if (target == L.First) {
        deleteFirst(L, P);
    } else if (target == L.Last) {
        deleteLast(L, P);
    } else {
        pendahulu = target->prev;
        deleteAfter(L, pendahulu, P);
    }
}

address findPaket(ListPaket L, string idPaket) {
    address Q = L.First;
    bool ketemu = false;

    while (Q != nullptr && !ketemu) {
        if (Q->info.idPaket == idPaket) {
            ketemu = true;
        } else {
            Q = Q->next;
        }
    }
    return Q;
}

void showPaket(ListPaket L) {
    address Q = L.First;
    int nomor = 1;

    if (isEmpty(L)) {
        cout << "Daftar paket wisata kosong." << endl;
    } else {
        cout << "Daftar Paket Wisata:" << endl;
        while (Q != nullptr) {
            cout << nomor << ". ID Paket   : " << Q->info.idPaket << endl;
            cout << "Nama Paket : " << Q->info.namaPaket << endl;
            cout << "Harga      : " << Q->info.harga << endl;
            cout << "Durasi     : " << Q->info.durasi << " hari" << endl;
            Q = Q->next;
            nomor++;
        }
    }
}

int countPaket(ListPaket L) {
    address Q = L.First;
    int jumlah = 0;

    while (Q != nullptr) {
        jumlah++;
        Q = Q->next;
    }
    return jumlah;
}
