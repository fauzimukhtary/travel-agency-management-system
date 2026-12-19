#ifndef RELASI_H_INCLUDED
#define RELASI_H_INCLUDED

#include <iostream>
#include "paket.h"
#include "destinasi.h"

using namespace std;

typedef struct elmRelasi *addressRelasi;

struct elmRelasi {
    addressRelasi next;
    addressPaket paket;
    addressDestinasi destinasi;
};

struct ListRelasi {
    addressRelasi First;
};

void createListRelasi(ListRelasi &L);
addressRelasi alokasiRelasi(addressPaket P, addressDestinasi D);
void dealokasiRelasi(addressRelasi &R);
bool isEmptyRelasi(ListRelasi L);
void insertFirstRelasi(ListRelasi &L, addressRelasi R);
void deleteFirstRelasi(ListRelasi &L, addressRelasi &R);
void deleteLastRelasi(ListRelasi &L, addressRelasi &R);
void deleteAfterRelasi(ListRelasi &L, addressRelasi Prec, addressRelasi &R);
addressRelasi findRelasi(ListRelasi L, addressPaket P, addressDestinasi D);
void connectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil);
void disconnectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil);
void disconnectAllByPaket(ListRelasi &L, addressPaket P);
void disconnectAllByDestinasi(ListRelasi &L, addressDestinasi D);
void showDestinasiByPaket(ListRelasi L, addressPaket P);
void showPaketByDestinasi(ListRelasi L, addressDestinasi D);
int countDestinasiByPaket(ListRelasi L, addressPaket P);

#endif // RELASI_H_INCLUDED
