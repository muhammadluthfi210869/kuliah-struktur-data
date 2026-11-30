#ifndef ARRAY_IMPL_H
#define ARRAY_IMPL_H

#include "perpustakaan.h"

// Fungsi khusus untuk implementasi array
void initArray(Perpustakaan* p);
void insertBuku_Array(Perpustakaan* p, const char* judul, int stok);
Buku* findBuku_Array(Perpustakaan* p, const char* judul);
void printDaftarBuku_Array(Perpustakaan* p);
void printDaftarAnggota_Array(Perpustakaan* p);
void freePerpustakaan_Array(Perpustakaan* p);

#endif 