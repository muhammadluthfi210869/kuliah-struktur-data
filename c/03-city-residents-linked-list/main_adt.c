#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CityList.h"

int main() {
    int pilihan;
    char namaKota[MAX_NAME_LENGTH];
    char namaPenduduk[MAX_NAME_LENGTH];
    char namaFile[100];
    
    // Initialize the city list
    initializeCityList();
    
    do {
        printf("\n=== SISTEM MANAJEMEN KOTA DAN PENDUDUK (ADT) ===\n");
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
        getchar(); // Clear the newline character
        
        switch (pilihan) {
            case 1:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0'; // Remove newline
                addCity(namaKota);
                break;
                
            case 2:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                printf("Masukkan nama penduduk: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                addResident(namaKota, namaPenduduk);
                break;
                
            case 3:
                printf("Masukkan nama kota yang akan dihapus: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                removeCity(namaKota);
                break;
                
            case 4:
                displayAllCities();
                break;
                
            case 5:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                displayCity(namaKota);
                break;
                
            case 6:
                printf("Masukkan nama kota: ");
                fgets(namaKota, MAX_NAME_LENGTH, stdin);
                namaKota[strcspn(namaKota, "\n")] = '\0';
                
                printf("Masukkan nama penduduk yang akan dihapus: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                removeResident(namaKota, namaPenduduk);
                break;
                
            case 7:
                printf("Masukkan nama penduduk yang dicari: ");
                fgets(namaPenduduk, MAX_NAME_LENGTH, stdin);
                namaPenduduk[strcspn(namaPenduduk, "\n")] = '\0';
                
                findResident(namaPenduduk);
                break;
                
            case 8:
                calculateStatistics();
                break;
                
            case 9:
                printf("Masukkan nama file untuk menyimpan data: ");
                fgets(namaFile, 100, stdin);
                namaFile[strcspn(namaFile, "\n")] = '\0';
                
                saveToFile(namaFile);
                break;
                
            case 10:
                printf("Masukkan nama file untuk memuat data: ");
                fgets(namaFile, 100, stdin);
                namaFile[strcspn(namaFile, "\n")] = '\0';
                
                loadFromFile(namaFile);
                break;
                
            case 0:
                printf("Keluar dari program. Membersihkan memori...\n");
                cleanupMemory();
                break;
                
            default:
                printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
    
    return 0;
} 