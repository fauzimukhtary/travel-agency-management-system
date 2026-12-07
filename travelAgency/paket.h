#ifndef PAKET_H_INCLUDED
#define PAKET_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmPaket *address;

struct infotype {
    string idPaket;
    string namaPaket;
    int harga;
    int durasi;
};

struct elmPaket {
    infotype info;
    address next;
    address prev;
};

struct ListPaket {
    address First;
    address Last;
};

void createList(ListPaket &L);
address alokasi(infotype x);
void dealokasi(address &P);
bool isEmpty(ListPaket L);
void insertLast(ListPaket &L, address P);
void deleteFirst(ListPaket &L, address &P);
void deleteLast(ListPaket &L, address &P);
void deleteAfter(ListPaket &L, address Prec, address &P);
void deletePaket(ListPaket &L, string idPaket, address &P);
address findPaket(ListPaket L, string idPaket);
void showPaket(ListPaket L);
int countPaket(ListPaket L);

#endif // PAKET_H_INCLUDED
