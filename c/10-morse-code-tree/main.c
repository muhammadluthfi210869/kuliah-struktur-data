#include "morse_tree.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void displayMenu() {
    printf("\n=== PROGRAM KONVERSI MORSE ===\n");
    printf("1. Tampilkan Traversal Inorder\n");
    printf("2. Konversi Teks ke Morse\n");
    printf("3. Dekode Morse ke Teks\n");
    printf("4. Konversi File\n");
    printf("0. Keluar\n");
    printf("Pilih menu (0-4): ");
}

int main() {
    int choice;
    char text[100];
    char morse[100];
    char input_file[100];
    char output_file[100];

    do {
        clearScreen();
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Membersihkan buffer

        switch(choice) {
            case 1:
                printf("\nInorder traversal:\n");
                inorder(0);
                printf("\n");
                break;

            case 2:
                printf("\nMasukkan teks: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = 0; // Menghapus newline
                printf("Hasil konversi ke Morse:\n");
                text_to_morse(text);
                printf("\n");
                break;

            case 3:
                printf("\nMasukkan kode morse (pisahkan dengan spasi): ");
                fgets(morse, sizeof(morse), stdin);
                morse[strcspn(morse, "\n")] = 0; // Menghapus newline
                printf("Hasil dekode:\n");
                morse_to_text(morse);
                printf("\n");
                break;

            case 4:
                printf("\nMasukkan nama file input: ");
                fgets(input_file, sizeof(input_file), stdin);
                input_file[strcspn(input_file, "\n")] = 0;
                printf("Masukkan nama file output: ");
                fgets(output_file, sizeof(output_file), stdin);
                output_file[strcspn(output_file, "\n")] = 0;
                file_conversion(input_file, output_file);
                printf("Konversi file selesai!\n");
                break;

            case 0:
                printf("\nTerima kasih telah menggunakan program ini!\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
        }

        if (choice != 0) {
            printf("\nTekan Enter untuk melanjutkan...");
            getchar();
        }

    } while (choice != 0);

    return 0;
}