#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

// Struktur untuk penduduk (linked list)
typedef struct PendudukNode {
    char nama[MAX_NAME_LENGTH];
    struct PendudukNode* next;
} Penduduk;

// Struktur untuk kota (linked list)
typedef struct KotaNode {
    char nama[MAX_NAME_LENGTH];
    Penduduk* daftarPenduduk;
    struct KotaNode* next;
    int jumlahPenduduk;
} Kota;

// Head pointer untuk linked list kota
Kota* headKota = NULL;

// Deklarasi fungsi
void tambahKota(const char* namaKota);
void tambahPenduduk(const char* namaKota, const char* namaPenduduk);
void hapusKota(const char* namaKota);
void tampilkanSemua();
void tampilkanKota(const char* namaKota);
Kota* cariKota(const char* namaKota);
void hapusPenduduk(const char* namaKota, const char* namaPenduduk);
void cariPenduduk(const char* namaPenduduk);
void hitungStatistik();
void simpanKeFile(const char* namaFile);
void muatDariFile(const char* namaFile);
void bersihkanMemori();

int main() {
    int pilihan;
    char namaKota[MAX_NAME_LENGTH];
    char namaPenduduk[MAX_NAME_LENGTH];
    char namaFile[100];
    
    do {
        printf("\n=== SISTEM MANAJEMEN KOTA DAN PENDUDUK ===\n");
        printf("1. Tambah Kota Baru\n");
        printf("2. Tambah Penduduk ke Kota\n");
        printf("3. Hapus Kota\n");
        printf("4. Tampilkan Semua Data\n");
        printf("5. Tampilkan Penduduk Kota Tertentu\n");
        printf("6. Hapus Penduduk\n");
        printf("7. Cari Penduduk\n");
        printf("8. Hitung Statistik\n");
        printf("9. Simpan ke File\n");
        printf("10. Muat dari File\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar(); // Membersihkan karakter newline di buffer
        
        switch (pilihan) {
            case 1:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0'; // Menghapus newline
                tambahKota(namaKota);
                break;
                
            case 2:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                printf("Masukkan nama penduduk: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                tambahPenduduk(namaKota, namaPenduduk);
                break;
                
            case 3:
                printf("Masukkan nama kota yang akan dihapus: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                hapusKota(namaKota);
                break;
                
            case 4:
                tampilkanSemua();
                break;
                
            case 5:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                tampilkanKota(namaKota);
                break;
                
            case 6:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                printf("Masukkan nama penduduk yang akan dihapus: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                hapusPenduduk(namaKota, namaPenduduk);
                break;
                
            case 7:
                printf("Masukkan nama penduduk yang dicari: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                cariPenduduk(namaPenduduk);
                break;
                
            case 8:
                hitungStatistik();
                break;
                
            case 9:
                printf("Masukkan nama file untuk menyimpan data: ");
                fgets(namaFile, 100, stdin);
                namaFile[strcspn(namaFile, "\n")] = '\0';
                
                simpanKeFile(namaFile);
                break;
                
            case 10:
                printf("Masukkan nama file untuk memuat data: ");
                fgets(namaFile, 100, stdin);
                namaFile[strcspn(namaFile, "\n")] = '\0';
                
                muatDariFile(namaFile);
                break;
                
            case 0:
                printf("Keluar dari program. Membersihkan memori...\n");
                bersihkanMemori();
                break;
                
            default:
                printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
    
    return 0;
}

// Fungsi untuk menambahkan kota baru
void tambahKota(const char* namaKota) {
    // Periksa apakah kota sudah ada
    if (cariKota(namaKota) != NULL) {
        printf("Kota %s sudah ada dalam sistem.\n", namaKota);
        return;
    }
    
    // Alokasi memori untuk kota baru
    Kota* baru = (Kota*)malloc(sizeof(Kota));
    if (baru == NULL) {
        printf("Alokasi memori gagal!\n");
        return;
    }
    
    // Inisialisasi data kota baru
    strcpy(baru->nama, namaKota);
    baru->daftarPenduduk = NULL;
    baru->jumlahPenduduk = 0;
    baru->next = NULL;
    
    // Tambahkan ke linked list kota
    if (headKota == NULL) {
        headKota = baru;
    } else {
        Kota* current = headKota;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = baru;
    }
    
    printf("Kota %s berhasil ditambahkan.\n", namaKota);
}

// Fungsi untuk menambahkan penduduk ke kota tertentu
void tambahPenduduk(const char* namaKota, const char* namaPenduduk) {
    // Cari kota
    Kota* kota = cariKota(namaKota);
    if (kota == NULL) {
        printf("Kota %s tidak ditemukan.\n", namaKota);
        return;
    }
    
    // Alokasi memori untuk penduduk baru
    Penduduk* baru = (Penduduk*)malloc(sizeof(Penduduk));
    if (baru == NULL) {
        printf("Alokasi memori gagal!\n");
        return;
    }
    
    // Inisialisasi data penduduk baru
    strcpy(baru->nama, namaPenduduk);
    baru->next = NULL;
    
    // Tambahkan ke linked list penduduk
    if (kota->daftarPenduduk == NULL) {
        kota->daftarPenduduk = baru;
    } else {
        Penduduk* current = kota->daftarPenduduk;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = baru;
    }
    
    kota->jumlahPenduduk++;
    printf("Penduduk %s berhasil ditambahkan ke kota %s.\n", namaPenduduk, namaKota);
}

// Fungsi untuk menghapus kota beserta semua penduduknya
void hapusKota(const char* namaKota) {
    if (headKota == NULL) {
        printf("Tidak ada kota dalam sistem.\n");
        return;
    }
    
    Kota* prev = NULL;
    Kota* current = headKota;
    
    // Cari kota dalam linked list
    while (current != NULL && strcmp(current->nama, namaKota) != 0) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Kota %s tidak ditemukan.\n", namaKota);
        return;
    }
    
    // Hapus semua penduduk dari kota
    Penduduk* pendudukCurrent = current->daftarPenduduk;
    Penduduk* pendudukTemp;
    
    while (pendudukCurrent != NULL) {
        pendudukTemp = pendudukCurrent;
        pendudukCurrent = pendudukCurrent->next;
        free(pendudukTemp);
    }
    
    // Hapus kota dari linked list
    if (prev == NULL) {
        headKota = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    printf("Kota %s beserta semua penduduknya berhasil dihapus.\n", namaKota);
}

// Fungsi untuk menampilkan semua kota dan penduduknya
void tampilkanSemua() {
    if (headKota == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    printf("\n=== DAFTAR KOTA DAN PENDUDUK ===\n");
    Kota* kotaCurrent = headKota;
    int kotaNum = 1;
    
    while (kotaCurrent != NULL) {
        printf("\n%d. Kota: %s (Penduduk: %d)\n", kotaNum++, kotaCurrent->nama, kotaCurrent->jumlahPenduduk);
        
        if (kotaCurrent->jumlahPenduduk == 0) {
            printf("   Tidak ada penduduk di kota ini.\n");
        } else {
            Penduduk* pendudukCurrent = kotaCurrent->daftarPenduduk;
            int pendudukNum = 1;
            
            while (pendudukCurrent != NULL) {
                printf("   %d.%d. %s\n", kotaNum-1, pendudukNum++, pendudukCurrent->nama);
                pendudukCurrent = pendudukCurrent->next;
            }
        }
        
        kotaCurrent = kotaCurrent->next;
    }
}

// Fungsi untuk menampilkan penduduk kota tertentu
void tampilkanKota(const char* namaKota) {
    Kota* kota = cariKota(namaKota);
    if (kota == NULL) {
        printf("Kota %s tidak ditemukan.\n", namaKota);
        return;
    }
    
    printf("\n=== PENDUDUK KOTA %s ===\n", kota->nama);
    
    if (kota->jumlahPenduduk == 0) {
        printf("Tidak ada penduduk di kota ini.\n");
        return;
    }
    
    Penduduk* current = kota->daftarPenduduk;
    int num = 1;
    
    while (current != NULL) {
        printf("%d. %s\n", num++, current->nama);
        current = current->next;
    }
}

// Fungsi untuk mencari kota dalam linked list
Kota* cariKota(const char* namaKota) {
    Kota* current = headKota;
    
    while (current != NULL) {
        if (strcmp(current->nama, namaKota) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

// Fungsi untuk menghapus penduduk tertentu dari kota
void hapusPenduduk(const char* namaKota, const char* namaPenduduk) {
    Kota* kota = cariKota(namaKota);
    if (kota == NULL) {
        printf("Kota %s tidak ditemukan.\n", namaKota);
        return;
    }
    
    if (kota->daftarPenduduk == NULL) {
        printf("Tidak ada penduduk di kota %s.\n", namaKota);
        return;
    }
    
    Penduduk* prev = NULL;
    Penduduk* current = kota->daftarPenduduk;
    
    // Cari penduduk dalam linked list
    while (current != NULL && strcmp(current->nama, namaPenduduk) != 0) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Penduduk %s tidak ditemukan di kota %s.\n", namaPenduduk, namaKota);
        return;
    }
    
    // Hapus penduduk dari linked list
    if (prev == NULL) {
        kota->daftarPenduduk = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    kota->jumlahPenduduk--;
    printf("Penduduk %s berhasil dihapus dari kota %s.\n", namaPenduduk, namaKota);
}

// Fungsi untuk mencari penduduk di semua kota
void cariPenduduk(const char* namaPenduduk) {
    if (headKota == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    printf("\n=== HASIL PENCARIAN PENDUDUK: %s ===\n", namaPenduduk);
    
    int ditemukan = 0;
    Kota* kotaCurrent = headKota;
    
    while (kotaCurrent != NULL) {
        Penduduk* pendudukCurrent = kotaCurrent->daftarPenduduk;
        
        while (pendudukCurrent != NULL) {
            if (strcmp(pendudukCurrent->nama, namaPenduduk) == 0) {
                printf("Ditemukan di kota: %s\n", kotaCurrent->nama);
                ditemukan = 1;
            }
            pendudukCurrent = pendudukCurrent->next;
        }
        
        kotaCurrent = kotaCurrent->next;
    }
    
    if (!ditemukan) {
        printf("Penduduk %s tidak ditemukan di kota manapun.\n", namaPenduduk);
    }
}

// Fungsi untuk menghitung total kota dan penduduk
void hitungStatistik() {
    if (headKota == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    int totalKota = 0;
    int totalPenduduk = 0;
    Kota* current = headKota;
    
    while (current != NULL) {
        totalKota++;
        totalPenduduk += current->jumlahPenduduk;
        current = current->next;
    }
    
    printf("\n=== STATISTIK SISTEM ===\n");
    printf("Total kota: %d\n", totalKota);
    printf("Total penduduk: %d\n", totalPenduduk);
    
    printf("\nJumlah penduduk per kota:\n");
    current = headKota;
    while (current != NULL) {
        printf("- %s: %d penduduk\n", current->nama, current->jumlahPenduduk);
        current = current->next;
    }
}

// Fungsi untuk menyimpan data ke file
void simpanKeFile(const char* namaFile) {
    FILE* file = fopen(namaFile, "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk penulisan.\n");
        return;
    }
    
    Kota* kotaCurrent = headKota;
    
    while (kotaCurrent != NULL) {
        fprintf(file, "K:%s\n", kotaCurrent->nama);
        
        Penduduk* pendudukCurrent = kotaCurrent->daftarPenduduk;
        while (pendudukCurrent != NULL) {
            fprintf(file, "P:%s\n", pendudukCurrent->nama);
            pendudukCurrent = pendudukCurrent->next;
        }
        
        kotaCurrent = kotaCurrent->next;
    }
    
    fclose(file);
    printf("Data berhasil disimpan ke file %s.\n", namaFile);
}

// Fungsi untuk memuat data dari file
void muatDariFile(const char* namaFile) {
    FILE* file = fopen(namaFile, "r");
    if (file == NULL) {
        printf("Gagal membuka file %s. File mungkin tidak ada.\n", namaFile);
        return;
    }
    
    // Bersihkan data yang ada
    bersihkanMemori();
    
    char buffer[MAX_NAME_LENGTH + 3]; // +3 untuk "K:" atau "P:" dan '\n'
    char currentKota[MAX_NAME_LENGTH] = "";
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Hapus newline
        
        if (buffer[0] == 'K' && buffer[1] == ':') {
            // Ini adalah data kota
            strcpy(currentKota, buffer + 2); // Skip "K:"
            tambahKota(currentKota);
        } else if (buffer[0] == 'P' && buffer[1] == ':' && currentKota[0] != '\0') {
            // Ini adalah data penduduk
            char namaPenduduk[MAX_NAME_LENGTH];
            strcpy(namaPenduduk, buffer + 2); // Skip "P:"
            tambahPenduduk(currentKota, namaPenduduk);
        }
    }
    
    fclose(file);
    printf("Data berhasil dimuat dari file %s.\n", namaFile);
}

// Fungsi untuk membersihkan semua memori yang dialokasikan
void bersihkanMemori() {
    Kota* kotaCurrent = headKota;
    Kota* kotaTemp;
    
    while (kotaCurrent != NULL) {
        // Hapus semua penduduk dari kota
        Penduduk* pendudukCurrent = kotaCurrent->daftarPenduduk;
        Penduduk* pendudukTemp;
        
        while (pendudukCurrent != NULL) {
            pendudukTemp = pendudukCurrent;
            pendudukCurrent = pendudukCurrent->next;
            free(pendudukTemp);
        }
        
        // Hapus kota
        kotaTemp = kotaCurrent;
        kotaCurrent = kotaCurrent->next;
        free(kotaTemp);
    }
    
    headKota = NULL;
    printf("Semua memori telah dibersihkan.\n");
} 