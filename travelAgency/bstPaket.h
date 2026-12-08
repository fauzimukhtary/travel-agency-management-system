#ifndef BSTPAKET_H_INCLUDED
#define BSTPAKET_H_INCLUDED
#include <iostream>
#include "paket.h"

using namespace std;

typedef struct nodeBSTPaket *addressBSTPaket;

struct nodeBSTPaket {
    int harga;
    adrPaket paket;
    addressBSTPaket left;
    addressBSTPaket right;
};

void createBSTPaket(addressBSTPaket &root);
addressBSTPaket alokasiNodeBSTPaket(int harga, adrPaket paket);
void dealokasiNodeBSTPaket(addressBSTPaket &p);
bool isEmptyBSTPaket(addressBSTPaket root);
void insertBSTPaket(addressBSTPaket &root, addressBSTPaket p);
addressBSTPaket findMinNodeBSTPaket(addressBSTPaket root);
addressBSTPaket findMaxNodeBSTPaket(addressBSTPaket root);
void deleteBSTPaket(addressBSTPaket &root, int harga, adrPaket paket, bool &berhasil);
void inorderBSTPaket(addressBSTPaket root);
void showTermurahBSTPaket(addressBSTPaket root);
void showTermahalBSTPaket(addressBSTPaket root);
void showRangeHargaBSTPaket(addressBSTPaket root, int hargaMin, int hargaMax);

#endif // BSTPAKET_H_INCLUDED
