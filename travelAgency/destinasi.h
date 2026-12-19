#ifndef DESTINASI_H_INCLUDED
#define DESTINASI_H_INCLUDED
#include <iostream>

using namespace std;

struct infotypeDestinasi {
    string idDestinasi;
    string namaDestinasi;
    string kota;
    string kategori;
};

typedef struct elmDestinasi *addressDestinasi;

struct elmDestinasi {
    infotypeDestinasi info;
    addressDestinasi next;
};

struct ListDestinasi {
    addressDestinasi First;
};

void createListDestinasi(ListDestinasi &L);
addressDestinasi alokasiDestinasi(infotypeDestinasi x);
void dealokasiDestinasi(addressDestinasi &P);
bool isEmptyDestinasi(ListDestinasi L);
void insertFirstDestinasi(ListDestinasi &L, addressDestinasi P);
void deleteFirstDestinasi(ListDestinasi &L, addressDestinasi &P);
void deleteLastDestinasi(ListDestinasi &L, addressDestinasi &P);
void deleteAfterDestinasi(ListDestinasi &L, addressDestinasi Prec, addressDestinasi &P);
void deleteDestinasi(ListDestinasi &L, string idDestinasi, addressDestinasi &P);
addressDestinasi findDestinasi(ListDestinasi L, string idDestinasi);
void showDestinasi(ListDestinasi L);
int countDestinasi(ListDestinasi L);

#endif // DESTINASI_H_INCLUDED
