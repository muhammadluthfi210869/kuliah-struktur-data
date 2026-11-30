#include "dll_impl.h"

// Inisialisasi double linked list
void initDLL(Perpustakaan* p) {
    p->dl_head = NULL;
    p->dl_tail = NULL;
    p->metode = 2; // Double Linked List
}

// Implementasi double linked list untuk menambahkan buku
void insertBuku_DLL(Perpustakaan* p, const char* judul, int stok) {
    Buku* newBuku = createBuku(judul, stok);
    
    if (p->dl_head == NULL) {
        p->dl_head = newBuku;
        p->dl_tail = newBuku;
    } else {
        newBuku->prev = p->dl_tail;
        p->dl_tail->next = newBuku;
        p->dl_tail = newBuku;
    }
    printf("Buku '%s' berhasil ditambahkan (stok: %d).\n", judul, stok);
}

// Implementasi double linked list untuk mencari buku
Buku* findBuku_DLL(Perpustakaan* p, const char* judul) {
    Buku* current = p->dl_head;
    while (current != NULL) {
        if (strcmp(current->judul, judul) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Implementasi double linked list untuk menampilkan daftar buku
void printDaftarBuku_DLL(Perpustakaan* p) {
    Buku* current = p->dl_head;
    if (current == NULL) {
        printf("Tidak ada buku dalam daftar.\n");
        return;
    }
    
    while (current != NULL) {
        printf("Buku: %s (Stok: %d)\n", current->judul, current->stok);
        printf("  Antrian: ");
        Anggota* anggota = current->antrianPrioritas;
        if (anggota == NULL) {
            printf("Tidak ada\n");
        } else {
            while (anggota != NULL) {
                printf("%s (Level: %d) -> ", anggota->nama, anggota->level);
                anggota = anggota->next;
            }
            printf("Selesai\n");
        }
        current = current->next;
    }
}

// Implementasi double linked list untuk menampilkan daftar anggota
void printDaftarAnggota_DLL(Perpustakaan* p) {
    int count = 0;
    Buku* current = p->dl_head;
    
    if (current == NULL) {
        printf("Tidak ada anggota dalam daftar.\n");
        return;
    }
    
    while (current != NULL) {
        Anggota* anggota = current->antrianPrioritas;
        while (anggota != NULL) {
            printf("Anggota: %s (Level: %d)\n", anggota->nama, anggota->level);
            printf("  Riwayat:\n");
            printStack(&anggota->riwayat);
            count++;
            anggota = anggota->next;
        }
        current = current->next;
    }
    
    if (count == 0) {
        printf("Tidak ada anggota dalam daftar.\n");
    }
}

// Implementasi double linked list untuk membersihkan memori
void freePerpustakaan_DLL(Perpustakaan* p) {
    Buku* current = p->dl_head;
    while (current != NULL) {
        // Bebaskan semua anggota untuk buku ini
        Anggota* anggota = current->antrianPrioritas;
        while (anggota != NULL) {
            Anggota* temp = anggota;
            anggota = anggota->next;
            freeStack(&temp->riwayat);
            free(temp);
        }
        
        Buku* temp = current;
        current = current->next;
        free(temp);
    }
    p->dl_head = NULL;
    p->dl_tail = NULL;
} 