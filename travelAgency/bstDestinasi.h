#ifndef BSTDESTINASI_H_INCLUDED
#define BSTDESTINASI_H_INCLUDED
#include <iostream>
#include "destinasi.h"

using namespace std;

typedef struct nodeBSTDestinasi *addressBSTDestinasi;

struct nodeBSTDestinasi {
    string idDestinasi;
    addressDestinasi destinasi;
    addressBSTDestinasi left;
    addressBSTDestinasi right;
};

void createBSTDestinasi(addressBSTDestinasi &root);
addressBSTDestinasi alokasiNodeBSTDestinasi(string idDestinasi, addressDestinasi pDestinasi);
void dealokasiNodeBSTDestinasi(addressBSTDestinasi &P);
bool isEmptyBSTDestinasi(addressBSTDestinasi root);
void insertBSTDestinasi(addressBSTDestinasi &root, addressBSTDestinasi P);
addressBSTDestinasi searchBSTDestinasi(addressBSTDestinasi root, string idDestinasi);
addressBSTDestinasi findMinNodeBSTDestinasi(addressBSTDestinasi root);
void deleteBSTDestinasi(addressBSTDestinasi &root, string idDestinasi, bool &berhasil);
void inorderBSTDestinasi(addressBSTDestinasi root);

#endif // BSTDESTINASI_H_INCLUDED
