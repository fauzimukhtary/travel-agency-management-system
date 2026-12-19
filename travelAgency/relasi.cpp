#include "relasi.h"

void createListRelasi(ListRelasi &L)
{
    /* I.S. : -
       F.S. : list kosong (First = nullptr) */
    L.First = nullptr;
}

addressRelasi alokasiRelasi(addressPaket P, addressDestinasi D)
{
    /* I.S. : P (pointer ke paket) dan D (pointer ke destinasi) terdefinisi
       F.S. : mengembalikan pointer ke elemen relasi baru berisi P dan D, next = nullptr */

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
       F.S. : memori R dibebaskan dan R = nullptr */
    delete R;
    R = nullptr;
}

bool isEmptyRelasi(ListRelasi L)
{
    /* I.S. : list terdefinisi
       F.S. : true jika list kosong */
    return !L.First;
}

void insertFirstRelasi(ListRelasi &L, addressRelasi R)
{
    /* I.S. : list terdefinisi, bisa kosong; R elemen relasi baru
              (paket dan destinasi yang ditunjuk sudah ada)
       F.S. : R menjadi elemen pertama, elemen relasi baru berada di awal
              list relasi */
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
    else
    {
        R = nullptr;
    }
}

void deleteLastRelasi(ListRelasi &L, addressRelasi &R)
{
    /* I.S. : list terdefinisi
       F.S. : elemen terakhir dilepas dan ditunjuk R (tidak di-dealokasi);
              jika list kosong, R = nullptr */
    addressRelasi ptrBeforeR;

    if (!isEmptyRelasi(L))
    {
        if (!L.First->next)
        {
            deleteFirstRelasi(L, R);
        }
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
    else
    {
        R = nullptr;
    }
}

void deleteAfterRelasi(ListRelasi &L, addressRelasi Prec, addressRelasi &R)
{
    /* I.S. : list terdefinisi, Prec elemen di dalam list
       F.S. : elemen setelah Prec dilepas dan ditunjuk R (tidak di-dealokasi);
              jika tidak ada elemen setelah Prec, R = nullptr */
    if (Prec && Prec->next)
    {
        R = Prec->next;
        Prec->next = R->next;
        R->next = nullptr;
    }
    else
    {
        R = nullptr;
    }
}

addressRelasi findRelasi(ListRelasi L, addressPaket P, addressDestinasi D)
{
    /* I.S. : list L terdefinisi, parameter pencarian: pointer ke paket (P)
              dan pointer ke destinasi (D) terdefinisi.
       F.S. : mengembalikan pointer ke elemen relasi yang paketnya adalah P
              dan destinasinya adalah D. Jika tidak ketemu mengembalikan nullptr. */

    addressRelasi ptr;

    ptr = L.First;
    while (ptr && !(ptr->paket == P && ptr->destinasi == D))
    {
        ptr = ptr->next;
    }
    return ptr;
}

void connectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil)
{
    /* I.S. : list relasi terdefinisi, paket P dan destinasi D sudah ada
       F.S. : jika P dan D bukan nullptr dan pasangan belum ada, elemen relasi
              baru berada di awal list relasi dan berhasil = true.
              Jika tidak, list tidak berubah dan berhasil = false */

    addressRelasi R;

    berhasil = false;
    if (P != nullptr && D != nullptr)
    {
        if (findRelasi(L, P, D) == nullptr)
        {
            R = alokasiRelasi(P, D);
            insertFirstRelasi(L, R);
            berhasil = true;
        }
    }
}

void disconnectRelasi(ListRelasi &L, addressPaket P, addressDestinasi D, bool &berhasil)
{
    /* I.S. : list relasi terdefinisi
       F.S. : elemen relasi yang sesuai dengan pasangan P dan D terhapus dan
              di-dealokasi, berhasil = true. Jika tidak ditemukan, list tidak
              berubah dan berhasil = false */

    addressRelasi cur;
    addressRelasi prec;
    addressRelasi R;
    bool ketemu;

    cur = L.First;
    prec = nullptr;
    ketemu = false;
    while (cur != nullptr && !ketemu)
    {
        if (cur->paket == P && cur->destinasi == D)
        {
            ketemu = true;
        }
        else
        {
            prec = cur;
            cur = cur->next;
        }
    }

    if (ketemu)
    {
        if (prec == nullptr)
        {
            deleteFirstRelasi(L, R);
        }
        else
        {
            deleteAfterRelasi(L, prec, R);
        }
        dealokasiRelasi(R);
        berhasil = true;
    }
    else
    {
        berhasil = false;
    }
}

void disconnectAllByPaket(ListRelasi &L, addressPaket P)
{
    /* I.S. : list relasi terdefinisi, P terdefinisi
       F.S. : semua elemen relasi yang menunjuk paket P terhapus dan
              di-dealokasi. Elemen paket dan destinasi tidak diubah */

    addressRelasi cur;
    addressRelasi prec;
    addressRelasi R;

    cur = L.First;
    prec = nullptr;
    while (cur != nullptr)
    {
        if (cur->paket == P)
        {
            if (prec == nullptr)
            {
                deleteFirstRelasi(L, R);
                cur = L.First;
            }
            else
            {
                deleteAfterRelasi(L, prec, R);
                cur = prec->next;
            }
            dealokasiRelasi(R);
        }
        else
        {
            prec = cur;
            cur = cur->next;
        }
    }
}

void disconnectAllByDestinasi(ListRelasi &L, addressDestinasi D)
{
    /* I.S. : list relasi terdefinisi, D terdefinisi
       F.S. : semua elemen relasi yang menunjuk destinasi D terhapus dan
              di-dealokasi. Elemen paket dan destinasi tidak diubah */

    addressRelasi cur;
    addressRelasi prec;
    addressRelasi R;

    cur = L.First;
    prec = nullptr;
    while (cur != nullptr)
    {
        if (cur->destinasi == D)
        {
            if (prec == nullptr)
            {
                deleteFirstRelasi(L, R);
                cur = L.First;
            }
            else
            {
                deleteAfterRelasi(L, prec, R);
                cur = prec->next;
            }
            dealokasiRelasi(R);
        }
        else
        {
            prec = cur;
            cur = cur->next;
        }
    }
}

void showDestinasiByPaket(ListRelasi L, addressPaket P)
{
    /* I.S. : list relasi terdefinisi, paket P valid
       F.S. : semua destinasi milik paket P tertampil. Jika tidak ada,
              tertampil pesan bahwa paket belum memiliki destinasi */

    addressRelasi ptr;
    int jumlah;

    ptr = L.First;
    jumlah = 0;
    while (ptr != nullptr)
    {
        if (ptr->paket == P)
        {
            jumlah++;
            cout << jumlah << ". "
                 << ptr->destinasi->info.idDestinasi << " | "
                 << ptr->destinasi->info.namaDestinasi << " | "
                 << ptr->destinasi->info.kota << " | "
                 << ptr->destinasi->info.kategori << endl;
        }
        ptr = ptr->next;
    }

    if (jumlah == 0)
    {
        cout << "Paket ini belum memiliki destinasi." << endl;
    }
}

void showPaketByDestinasi(ListRelasi L, addressDestinasi D)
{
    /* I.S. : list relasi terdefinisi, destinasi D valid
       F.S. : semua paket yang memuat destinasi D tertampil. Jika tidak ada,
              tertampil pesan bahwa destinasi belum masuk ke paket manapun */

    addressRelasi ptr;
    int jumlah;

    ptr = L.First;
    jumlah = 0;
    while (ptr != nullptr)
    {
        if (ptr->destinasi == D)
        {
            jumlah++;
            cout << jumlah << ". "
                 << ptr->paket->info.idPaket << " | "
                 << ptr->paket->info.namaPaket << " | "
                 << ptr->paket->info.harga << " | "
                 << ptr->paket->info.durasi << endl;
        }
        ptr = ptr->next;
    }

    if (jumlah == 0)
    {
        cout << "Destinasi ini belum masuk ke paket manapun." << endl;
    }
}

int countDestinasiByPaket(ListRelasi L, addressPaket P)
{
    /* I.S. : list relasi terdefinisi
       F.S. : jumlah destinasi paket P diperoleh, yaitu banyaknya elemen
              relasi yang menunjuk paket P */

    addressRelasi ptr;
    int jumlah;

    ptr = L.First;
    jumlah = 0;
    while (ptr != nullptr)
    {
        if (ptr->paket == P)
        {
            jumlah++;
        }
        ptr = ptr->next;
    }

    return jumlah;
}
