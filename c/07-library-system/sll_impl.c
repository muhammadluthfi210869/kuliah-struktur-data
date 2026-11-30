#include "sll_impl.h"

// Inisialisasi single linked list
void initSLL(Perpustakaan* p) {
    p->sl_head = NULL;
    p->metode = 1; // Single Linked List
}

// Implementasi single linked list untuk menambahkan buku
void insertBuku_SLL(Perpustakaan* p, const char* judul, int stok) {
    Buku* newBuku = createBuku(judul, stok);
    
    if (p->sl_head == NULL) {
        p->sl_head = newBuku;
    } else {
        Buku* current = p->sl_head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newBuku;
    }
    printf("Buku '%s' berhasil ditambahkan (stok: %d).\n", judul, stok);
}

// Implementasi single linked list untuk mencari buku
Buku* findBuku_SLL(Perpustakaan* p, const char* judul) {
    Buku* current = p->sl_head;
    while (current != NULL) {
        if (strcmp(current->judul, judul) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Implementasi single linked list untuk menampilkan daftar buku
void printDaftarBuku_SLL(Perpustakaan* p) {
    Buku* current = p->sl_head;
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

// Implementasi single linked list untuk menampilkan daftar anggota
void printDaftarAnggota_SLL(Perpustakaan* p) {
    int count = 0;
    Buku* current = p->sl_head;
    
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

// Implementasi single linked list untuk membersihkan memori
void freePerpustakaan_SLL(Perpustakaan* p) {
    Buku* current = p->sl_head;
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
    p->sl_head = NULL;
} 