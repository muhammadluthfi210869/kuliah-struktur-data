#ifndef SLL_IMPL_H
#define SLL_IMPL_H

#include "perpustakaan.h"

// Fungsi khusus untuk implementasi single linked list
void initSLL(Perpustakaan* p);
void insertBuku_SLL(Perpustakaan* p, const char* judul, int stok);
Buku* findBuku_SLL(Perpustakaan* p, const char* judul);
void printDaftarBuku_SLL(Perpustakaan* p);
void printDaftarAnggota_SLL(Perpustakaan* p);
void freePerpustakaan_SLL(Perpustakaan* p);

#endif 