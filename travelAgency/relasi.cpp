#include <iostream>
#include "relasi.h"

using namespace std;

void createListRelasi(ListRelasi &L)
{
    /* I.S. : -
       F.S. : list kosong (First = nullptr) */
    L.First = nullptr;
}

addressRelasi alokasiRelasi(addressPaket P, addressDestinasi D)
{
    /* I.S. : P (pointer ke paket) dan D (pointer ke destinasi) terdefinisi
       F.S. : mengembalikan pointer ke elemen relasi baru berisi P dan D,
              next = nullptr */

    addressRelasi ptr;

    ptr = new elmRelasi;
    ptr->next = nullptr;
    ptr->paket = P;
    ptr->destinasi = D;

    return ptr;
}

void dealokasiRelasi(addressRelasi &R)
{
    /* I.S. : R (pointer ke elemen relasi) terdefinisi,
            sudah lepas dari list, destinasi, dan paket
       F.S. : memori R dibebaskan */
    delete R;
}

bool isEmptyRelasi(ListRelasi L)
{
    /* I.S. : list terdefinisi
       F.S. : true jika list kosong */
    return !L.First;
}

void insertFirstRelasi(ListRelasi &L, addressRelasi R)
{
    /* I.S. : list terdefinisi, bisa kosong; R elemen baru
       F.S. : R menjadi elemen pertama */
    R->next = L.First;
    L.First = R;
}

void deleteFirstRelasi(ListRelasi &L, addressRelasi &R)
{
    /* I.S. : list terdefinisi
       F.S. : elemen pertama dilepas dan ditunjuk R (tidak di-dealokasi);
              jika list kosong, R = nullptr */
    if (!isEmptyRelasi(L))
    {
        R = L.First;
        L.First = L.First->next;
        R->next = nullptr;
    }
    else R = nullptr;
}

void deleteLastRelasi(ListRelasi &L, addressRelasi &R)
{
    /* I.S. : list terdefinisi
       F.S. : elemen terakhir dilepas dan ditunjuk R (tidak di-dealokasi);
              jika list kosong, R = nullptr */
    addressRelasi ptrBeforeR;

    if (!isEmptyRelasi(L))
    {
        if (!L.First->next) deleteFirstRelasi(L, R);
        else
        {
            R = L.First;
            ptrBeforeR = nullptr;
            while (R->next)
            {
                ptrBeforeR = R;
                R = R->next;
            }
            ptrBeforeR->next = nullptr;
        }
    }
    else R = nullptr;
}

void deleteAfterRelasi(ListRelasi &L, addressRelasi Prec, addressRelasi &R)
{
    /* I.S. : list terdefinisi, Prec elemen di dalam list
       F.S. : elemen setelah Prec dilepas dan ditunjuk P (tidak di-dealokasi);
              jika tidak ada elemen setelah Prec, P = nullptr */
    if (Prec && Prec->next)
    {
        R = Prec->next;
        Prec->next = R->next;
        R->next = nullptr;
    }
    else R = nullptr;
}

addressRelasi findRelasi(ListRelasi L, addressPaket P, addressDestinasi D)
{
    /* I.S. : list L terdefinisi, parameter pencarian: pointer ke paket (P)
              dan pointer ke destinasi (D) terdefinisi.
       F.S. : mengembalikan pointer ke elemen relasi yang paketnya adalah P
              dan destinasinya adalah D. Jika tidak ketemu mengembalikan NIL. */

    addressRelasi ptr;

    ptr = L.First;
    while (ptr && !(ptr->paket == P && ptr->destinasi == D)) ptr = ptr->next;
    return ptr;
}

void connectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil)
{

}

void disconnectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil)
{

}

void disconnectAllByPaket(ListRelasi &L, addressPaket P)
{

}

void disconnectAllByDestinasi(ListRelasi &L, addressDestinasi D)
{

}

void showDestinasiByPaket(ListRelasi L, addressPaket P)
{

}

void showPaketByDestinasi(ListRelasi L, addressDestinasi D)
{

}

int countDestinasiByPaket(ListRelasi L, addressPaket P)
{

}
