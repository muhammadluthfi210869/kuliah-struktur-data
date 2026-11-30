#include "array_impl.h"

// Inisialisasi array
void initArray(Perpustakaan* p) {
    p->arr_count = 0;
    p->metode = 3; // Array
}

// Implementasi array untuk menambahkan buku
void insertBuku_Array(Perpustakaan* p, const char* judul, int stok) {
    if (p->arr_count < MAX_BUKU) {
        strcpy(p->arr_buku[p->arr_count].judul, judul);
        p->arr_buku[p->arr_count].stok = stok;
        p->arr_buku[p->arr_count].next = NULL;
        p->arr_buku[p->arr_count].prev = NULL;
        p->arr_buku[p->arr_count].antrianPrioritas = NULL;
        p->arr_count++;
        printf("Buku '%s' berhasil ditambahkan (stok: %d).\n", judul, stok);
    } else {
        printf("Array penuh, tidak bisa menambahkan buku baru.\n");
    }
}

// Implementasi array untuk mencari buku
Buku* findBuku_Array(Perpustakaan* p, const char* judul) {
    for (int i = 0; i < p->arr_count; i++) {
        if (strcmp(p->arr_buku[i].judul, judul) == 0) {
            return &(p->arr_buku[i]);
        }
    }
    return NULL;
}

// Implementasi array untuk menampilkan daftar buku
void printDaftarBuku_Array(Perpustakaan* p) {
    if (p->arr_count == 0) {
        printf("Tidak ada buku dalam daftar.\n");
        return;
    }
    
    for (int i = 0; i < p->arr_count; i++) {
        printf("Buku: %s (Stok: %d)\n", p->arr_buku[i].judul, p->arr_buku[i].stok);
        printf("  Antrian: ");
        Anggota* anggota = p->arr_buku[i].antrianPrioritas;
        if (anggota == NULL) {
            printf("Tidak ada\n");
        } else {
            while (anggota != NULL) {
                printf("%s (Level: %d) -> ", anggota->nama, anggota->level);
                anggota = anggota->next;
            }
            printf("Selesai\n");
        }
    }
}

// Implementasi array untuk menampilkan daftar anggota
void printDaftarAnggota_Array(Perpustakaan* p) {
    int count = 0;
    
    if (p->arr_count == 0) {
        printf("Tidak ada anggota dalam daftar.\n");
        return;
    }
    
    for (int i = 0; i < p->arr_count; i++) {
        Anggota* anggota = p->arr_buku[i].antrianPrioritas;
        while (anggota != NULL) {
            printf("Anggota: %s (Level: %d)\n", anggota->nama, anggota->level);
            printf("  Riwayat:\n");
            printStack(&anggota->riwayat);
            count++;
            anggota = anggota->next;
        }
    }
    
    if (count == 0) {
        printf("Tidak ada anggota dalam daftar.\n");
    }
}

// Implementasi array untuk membersihkan memori
void freePerpustakaan_Array(Perpustakaan* p) {
    // Bebaskan semua anggota untuk setiap buku
    for (int i = 0; i < p->arr_count; i++) {
        Anggota* anggota = p->arr_buku[i].antrianPrioritas;
        while (anggota != NULL) {
            Anggota* temp = anggota;
            anggota = anggota->next;
            freeStack(&temp->riwayat);
            free(temp);
        }
    }
    p->arr_count = 0;
} 