#ifndef DLL_IMPL_H
#define DLL_IMPL_H

#include "perpustakaan.h"

// Fungsi khusus untuk implementasi double linked list
void initDLL(Perpustakaan* p);
void insertBuku_DLL(Perpustakaan* p, const char* judul, int stok);
Buku* findBuku_DLL(Perpustakaan* p, const char* judul);
void printDaftarBuku_DLL(Perpustakaan* p);
void printDaftarAnggota_DLL(Perpustakaan* p);
void freePerpustakaan_DLL(Perpustakaan* p);

#endif 