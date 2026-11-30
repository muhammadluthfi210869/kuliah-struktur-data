#ifndef PERPUSTAKAAN_H
#define PERPUSTAKAAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maksimum ukuran array untuk implementasi array
#define MAX_BUKU 100
#define MAX_ANGGOTA 100

// Forward declaration
struct Buku;
struct Anggota;

// Struktur untuk Stack (riwayat aktivitas)
typedef struct Aktivitas {
    char deskripsi[100];
    struct Aktivitas* next;
} Aktivitas;

typedef struct {
    Aktivitas* top;
} Stack;

// Struktur Anggota
typedef struct Anggota {
    char nama[50];
    int level; // 1: dosen, 2: mahasiswa, 3: umum
    struct Anggota* next; // pointer untuk anggota berikutnya dalam antrian
    struct Buku* buku;    // pointer ke buku yang dipinjam/diantri
    Stack riwayat;        // riwayat peminjaman
} Anggota;

// Struktur Buku
typedef struct Buku {
    char judul[50];
    int stok;
    
    // Pointer untuk implementasi linked list
    struct Buku* next;       // single linked list
    struct Buku* prev;       // tambahan untuk double linked list
    
    // Pointer ke anggota dengan prioritas tertinggi yang mengantri
    struct Anggota* antrianPrioritas;
} Buku;

// Struktur Perpustakaan untuk menyimpan daftar buku dengan tiga metode berbeda
typedef struct {
    // Single Linked List
    Buku* sl_head;
    
    // Double Linked List
    Buku* dl_head;
    Buku* dl_tail;
    
    // Array
    Buku arr_buku[MAX_BUKU];
    int arr_count;
    
    // Metode yang digunakan (1: SLL, 2: DLL, 3: Array)
    int metode;
} Perpustakaan;

// Fungsi Stack
void initStack(Stack* s);
void push(Stack* s, const char* desc);
void pop(Stack* s);
void printStack(Stack* s);
void freeStack(Stack* s);

// Fungsi bantuan
Buku* createBuku(const char* judul, int stok);
Anggota* findAnggota(Buku* buku, const char* nama);

// Fungsi-fungsi umum perpustakaan
void initPerpustakaan(Perpustakaan* p, int metode);
void insertBuku(Perpustakaan* p, const char* judul, int stok);
Buku* findBuku(Perpustakaan* p, const char* judul);
void pinjamBuku(Perpustakaan* p, Buku* buku, const char* namaAnggota, int levelAnggota);
void kembalikanBuku(Perpustakaan* p, Buku* buku);
void batalkanPeminjaman(Perpustakaan* p, Buku* buku, const char* namaAnggota);
void printDaftarBuku(Perpustakaan* p);
void printDaftarAnggota(Perpustakaan* p);
void freePerpustakaan(Perpustakaan* p);

// Fungsi menu
void mainMenu(Perpustakaan* p);
void subMenu(Perpustakaan* p);

#endif