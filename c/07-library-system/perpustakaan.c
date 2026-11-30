#include "perpustakaan.h"
#include "sll_impl.h"
#include "dll_impl.h"
#include "array_impl.h"

// Implementasi fungsi Stack
void initStack(Stack* s) {
    s->top = NULL;
}

void push(Stack* s, const char* desc) {
    Aktivitas* newNode = (Aktivitas*)malloc(sizeof(Aktivitas));
    strcpy(newNode->deskripsi, desc);
    newNode->next = s->top;
    s->top = newNode;
}

void pop(Stack* s) {
    if (s->top == NULL) return;
    Aktivitas* temp = s->top;
    s->top = s->top->next;
    free(temp);
}

void printStack(Stack* s) {
    Aktivitas* current = s->top;
    while (current != NULL) {
        printf("%s\n", current->deskripsi);
        current = current->next;
    }
}

void freeStack(Stack* s) {
    while (s->top != NULL) {
        pop(s);
    }
}

// Fungsi bantuan untuk membuat node Buku baru
Buku* createBuku(const char* judul, int stok) {
    Buku* newBuku = (Buku*)malloc(sizeof(Buku));
    strcpy(newBuku->judul, judul);
    newBuku->stok = stok;
    newBuku->next = NULL;
    newBuku->prev = NULL;
    newBuku->antrianPrioritas = NULL;
    return newBuku;
}

// Fungsi untuk mencari anggota berdasarkan nama
Anggota* findAnggota(Buku* buku, const char* nama) {
    Anggota* current = buku->antrianPrioritas;
    while (current != NULL) {
        if (strcmp(current->nama, nama) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Inisialisasi perpustakaan berdasarkan metode
void initPerpustakaan(Perpustakaan* p, int metode) {
    switch (metode) {
        case 1: // Single Linked List
            initSLL(p);
            break;
        case 2: // Double Linked List
            initDLL(p);
            break;
        case 3: // Array
            initArray(p);
            break;
        default:
            // Default ke Single Linked List jika metode tidak valid
            initSLL(p);
            break;
    }
}

// Fungsi untuk menambahkan buku (memilih implementasi berdasarkan metode)
void insertBuku(Perpustakaan* p, const char* judul, int stok) {
    switch (p->metode) {
        case 1: // Single Linked List
            insertBuku_SLL(p, judul, stok);
            break;
        case 2: // Double Linked List
            insertBuku_DLL(p, judul, stok);
            break;
        case 3: // Array
            insertBuku_Array(p, judul, stok);
            break;
    }
}

// Fungsi untuk mencari buku (memilih implementasi berdasarkan metode)
Buku* findBuku(Perpustakaan* p, const char* judul) {
    switch (p->metode) {
        case 1: // Single Linked List
            return findBuku_SLL(p, judul);
        case 2: // Double Linked List
            return findBuku_DLL(p, judul);
        case 3: // Array
            return findBuku_Array(p, judul);
        default:
            return NULL;
    }
}

// Fungsi untuk meminjam buku
void pinjamBuku(Perpustakaan* p, Buku* buku, const char* namaAnggota, int levelAnggota) {
    if (buku == NULL) {
        printf("Buku tidak ditemukan!\n");
        return;
    }
    
    // Membuat anggota baru
    Anggota* newAnggota = (Anggota*)malloc(sizeof(Anggota));
    strcpy(newAnggota->nama, namaAnggota);
    newAnggota->level = levelAnggota;
    newAnggota->buku = buku;
    newAnggota->next = NULL;
    initStack(&newAnggota->riwayat);
    
    char desc[100];
    
    if (buku->stok > 0) {
        // Buku tersedia, langsung pinjam
        buku->stok--;
        sprintf(desc, "Pinjam %s oleh %s", buku->judul, namaAnggota);
        push(&newAnggota->riwayat, desc);
        printf("%s berhasil meminjam '%s'.\n", namaAnggota, buku->judul);
    } else {
        // Buku habis, masuk antrian berdasarkan prioritas
        if (buku->antrianPrioritas == NULL || levelAnggota < buku->antrianPrioritas->level) {
            // Anggota dengan prioritas lebih tinggi atau antrian kosong
            newAnggota->next = buku->antrianPrioritas;
            buku->antrianPrioritas = newAnggota;
        } else {
            // Cari posisi yang tepat dalam antrian berdasarkan prioritas
            Anggota* current = buku->antrianPrioritas;
            while (current->next != NULL && current->next->level <= levelAnggota) {
                current = current->next;
            }
            newAnggota->next = current->next;
            current->next = newAnggota;
        }
        
        sprintf(desc, "Antri %s oleh %s", buku->judul, namaAnggota);
        push(&newAnggota->riwayat, desc);
        printf("%s berhasil mengantri untuk meminjam '%s'.\n", namaAnggota, buku->judul);
    }
}

// Fungsi untuk mengembalikan buku
void kembalikanBuku(Perpustakaan* p, Buku* buku) {
    if (buku == NULL) {
        printf("Buku tidak ditemukan!\n");
        return;
    }
    
    buku->stok++;
    printf("Buku '%s' berhasil dikembalikan.\n", buku->judul);
    
    // Cek apakah ada anggota yang mengantri
    if (buku->antrianPrioritas != NULL) {
        Anggota* nextPeminjam = buku->antrianPrioritas;
        buku->antrianPrioritas = nextPeminjam->next;
        
        buku->stok--;
        char desc[100];
        sprintf(desc, "Pinjam %s oleh %s (dari antrian)", buku->judul, nextPeminjam->nama);
        push(&nextPeminjam->riwayat, desc);
        
        printf("%s mendapatkan buku '%s' dari antrian.\n", nextPeminjam->nama, buku->judul);
        free(nextPeminjam); // Hapus dari antrian
    }
}

// Fungsi untuk membatalkan peminjaman
void batalkanPeminjaman(Perpustakaan* p, Buku* buku, const char* namaAnggota) {
    if (buku == NULL) {
        printf("Buku tidak ditemukan!\n");
        return;
    }
    
    if (buku->antrianPrioritas == NULL) {
        printf("Tidak ada antrian untuk buku '%s'.\n", buku->judul);
        return;
    }
    
    // Penanganan khusus jika anggota yang akan dibatalkan adalah yang pertama dalam antrian
    if (strcmp(buku->antrianPrioritas->nama, namaAnggota) == 0) {
        Anggota* temp = buku->antrianPrioritas;
        buku->antrianPrioritas = buku->antrianPrioritas->next;
        free(temp);
        printf("%s berhasil membatalkan antrian untuk buku '%s'.\n", namaAnggota, buku->judul);
        return;
    }
    
    // Cari anggota dalam antrian
    Anggota* current = buku->antrianPrioritas;
    while (current->next != NULL) {
        if (strcmp(current->next->nama, namaAnggota) == 0) {
            Anggota* temp = current->next;
            current->next = current->next->next;
            free(temp);
            printf("%s berhasil membatalkan antrian untuk buku '%s'.\n", namaAnggota, buku->judul);
            return;
        }
        current = current->next;
    }
    
    printf("%s tidak ditemukan dalam antrian buku '%s'.\n", namaAnggota, buku->judul);
}

// Fungsi untuk menampilkan daftar buku
void printDaftarBuku(Perpustakaan* p) {
    printf("\n=== DAFTAR BUKU ===\n");
    
    switch (p->metode) {
        case 1: // Single Linked List
            printDaftarBuku_SLL(p);
            break;
        case 2: // Double Linked List
            printDaftarBuku_DLL(p);
            break;
        case 3: // Array
            printDaftarBuku_Array(p);
            break;
    }
}

// Fungsi untuk menampilkan daftar anggota dengan riwayat
void printDaftarAnggota(Perpustakaan* p) {
    printf("\n=== DAFTAR ANGGOTA ===\n");
    
    switch (p->metode) {
        case 1: // Single Linked List
            printDaftarAnggota_SLL(p);
            break;
        case 2: // Double Linked List
            printDaftarAnggota_DLL(p);
            break;
        case 3: // Array
            printDaftarAnggota_Array(p);
            break;
    }
}

// Fungsi untuk membersihkan memori
void freePerpustakaan(Perpustakaan* p) {
    switch (p->metode) {
        case 1: // Single Linked List
            freePerpustakaan_SLL(p);
            break;
        case 2: // Double Linked List
            freePerpustakaan_DLL(p);
            break;
        case 3: // Array
            freePerpustakaan_Array(p);
            break;
    }
}

// Fungsi menu utama (pilihan implementasi)
void mainMenu(Perpustakaan* p) {
    int pilihan;
    
    printf("\n=== PILIH IMPLEMENTASI ===\n");
    printf("1. Single Linked List\n");
    printf("2. Double Linked List\n");
    printf("3. Array\n");
    printf("0. Keluar\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan);
    
    if (pilihan >= 1 && pilihan <= 3) {
        initPerpustakaan(p, pilihan);
        printf("Implementasi berhasil dipilih.\n");
        subMenu(p);
    } else if (pilihan != 0) {
        printf("Pilihan tidak valid.\n");
        mainMenu(p);
    }
}

// Modifikasi fungsi subMenu untuk menghilangkan opsi visualisasi
void subMenu(Perpustakaan* p) {
    int pilihan;
    char judul[50], nama[50];
    int stok, level;
    Buku* buku;
    
    do {
        printf("\n=== MENU PERPUSTAKAAN ===\n");
        printf("1. Tambah Buku\n");
        printf("2. Pinjam Buku\n");
        printf("3. Kembalikan Buku\n");
        printf("4. Batalkan Peminjaman\n");
        printf("5. Tampilkan Daftar Buku\n");
        printf("6. Tampilkan Daftar Anggota\n");
        printf("7. Kembali ke Menu Utama\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        
        switch (pilihan) {
            case 1: // Tambah Buku
                printf("Judul Buku: ");
                scanf(" %[^\n]", judul);
                printf("Stok: ");
                scanf("%d", &stok);
                insertBuku(p, judul, stok);
                break;
                
            case 2: // Pinjam Buku
                printf("Judul Buku: ");
                scanf(" %[^\n]", judul);
                buku = findBuku(p, judul);
                if (buku != NULL) {
                    printf("Nama Anggota: ");
                    scanf(" %[^\n]", nama);
                    printf("Level Anggota (1: Dosen, 2: Mahasiswa, 3: Umum): ");
                    scanf("%d", &level);
                    pinjamBuku(p, buku, nama, level);
                } else {
                    printf("Buku tidak ditemukan!\n");
                }
                break;
                
            case 3: // Kembalikan Buku
                printf("Judul Buku: ");
                scanf(" %[^\n]", judul);
                buku = findBuku(p, judul);
                if (buku != NULL) {
                    kembalikanBuku(p, buku);
                } else {
                    printf("Buku tidak ditemukan!\n");
                }
                break;
                
            case 4: // Batalkan Peminjaman
                printf("Judul Buku: ");
                scanf(" %[^\n]", judul);
                buku = findBuku(p, judul);
                if (buku != NULL) {
                    printf("Nama Anggota: ");
                    scanf(" %[^\n]", nama);
                    batalkanPeminjaman(p, buku, nama);
                } else {
                    printf("Buku tidak ditemukan!\n");
                }
                break;
                
            case 5: // Tampilkan Daftar Buku
                printDaftarBuku(p);
                break;
                
            case 6: // Tampilkan Daftar Anggota
                printDaftarAnggota(p);
                break;
                
            case 7: // Kembali ke Menu Utama
                freePerpustakaan(p);
                mainMenu(p);
                return;
                
            case 0: // Keluar
                printf("Terima kasih telah menggunakan program ini.\n");
                freePerpustakaan(p);
                break;
                
            default:
                printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);
}