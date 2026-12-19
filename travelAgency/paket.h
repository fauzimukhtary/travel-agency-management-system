#ifndef PAKET_H_INCLUDED
#define PAKET_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmPaket *addressPaket;

struct infotypePaket {
    string idPaket;
    string namaPaket;
    int harga;
    int durasi;
};

struct elmPaket {
    infotypePaket info;
    addressPaket next;
    addressPaket prev;
};

struct ListPaket {
    addressPaket First;
    addressPaket Last;
};

void createListPaket(ListPaket &L);
addressPaket alokasiPaket(infotypePaket x);
void dealokasiPaket(addressPaket &P);
bool isEmptyPaket(ListPaket L);
void insertLastPaket(ListPaket &L, addressPaket P);
void deleteFirstPaket(ListPaket &L, addressPaket &P);
void deleteLastPaket(ListPaket &L, addressPaket &P);
void deleteAfterPaket(ListPaket &L, addressPaket Prec, addressPaket &P);
void deletePaket(ListPaket &L, string idPaket, addressPaket &P);
addressPaket findPaket(ListPaket L, string idPaket);
void showPaket(ListPaket L);
int countPaket(ListPaket L);

#endif // PAKET_H_INCLUDED
