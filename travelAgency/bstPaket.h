#ifndef BSTPAKET_H_INCLUDED
#define BSTPAKET_H_INCLUDED
#include <iostream>
#include "paket.h"

using namespace std;

typedef struct nodeBSTPaket *addressBSTPaket;

struct nodeBSTPaket {
    int harga;
    addressPaket paket;
    addressBSTPaket left;
    addressBSTPaket right;
};

void createBSTPaket(addressBSTPaket &root);
addressBSTPaket alokasiNodeBSTPaket(int harga, addressPaket paket);
void dealokasiNodeBSTPaket(addressBSTPaket &p);
bool isEmptyBSTPaket(addressBSTPaket root);
void insertBSTPaket(addressBSTPaket &root, addressBSTPaket p);
addressBSTPaket findMinNodeBSTPaket(addressBSTPaket root);
addressBSTPaket findMaxNodeBSTPaket(addressBSTPaket root);
addressBSTPaket detachMinNodeBSTPaket(addressBSTPaket &root);
void deleteBSTPaket(addressBSTPaket &root, int harga, addressPaket paket, bool &berhasil);
void inorderBSTPaket(addressBSTPaket root);
void showTermurahBSTPaket(addressBSTPaket root);
void showTermahalBSTPaket(addressBSTPaket root);
void showRangeHargaBSTPaket(addressBSTPaket root, int hargaMin, int hargaMax);

#endif // BSTPAKET_H_INCLUDED
