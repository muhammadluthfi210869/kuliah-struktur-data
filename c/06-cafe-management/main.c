#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "menu.h"
#include "order_queue.h"
#include "stack.h"

void initializeMenuItems(MenuList* menu) {
    addMenuItem(menu, 1, "Espresso", 25000, 3);
    addMenuItem(menu, 2, "Cappuccino", 35000, 5);
    addMenuItem(menu, 3, "Latte", 35000, 5);
    addMenuItem(menu, 4, "Mocha", 40000, 6);
    addMenuItem(menu, 5, "Croissant", 30000, 2);
    addMenuItem(menu, 6, "Chocolate Cake", 45000, 1);
}

void displayStatistics(OrderQueue* queue) {
    int totalOrders;
    float totalRevenue;
    getStatistics(queue, &totalOrders, &totalRevenue);
    
    system("cls");
    printf("\n=== STATISTIK KAFE ===\n");
    printf("Total pesanan selesai: %d\n", totalOrders);
    printf("Total pendapatan: Rp.%.0f\n", totalRevenue);
}

int main() {
    MenuList* menu = createMenu();
    OrderQueue* orderQueue = createOrderQueue();
    
    initializeMenuItems(menu);
    char choice;

    do {
        printf("\n=== SISTEM MANAJEMEN KAFE ===\n");
        printf("1. Tampilkan Menu\n");
        printf("2. Tambah Pesanan\n");
        printf("3. Proses Pesanan Berikutnya\n");
        printf("4. Batalkan Pesanan Terakhir\n");
        printf("5. Tampilkan Antrian\n");
        printf("6. Tampilkan Statistik\n");
        printf("0. Keluar\n");
        printf("Pilihan Anda: ");
        choice = getch();
        printf("\n");

        switch (choice) {
            case '1':
                displayMenu(menu);
                break;
            case '2': {
                displayMenu(menu);
                int menuId;
                printf("\nMasukkan ID menu yang dipesan: ");
                scanf("%d", &menuId);
                MenuItem* item = findMenuItem(menu, menuId);
                enqueueOrder(orderQueue, item);
                break;
            }
            case '3': {
                Order* completed = dequeueOrder(orderQueue);
                if (completed != NULL) {
                    free(completed);
                }
                break;
            }
            case '4': {
                Stack* undoStack = getUndoStack(orderQueue);
                Order* lastOrder = peekOrder(undoStack);
                if (lastOrder != NULL) {
                    cancelOrder(orderQueue, lastOrder->order_id);
                    popOrder(undoStack);
                } else {
                    printf("Tidak ada pesanan yang dapat dibatalkan!\n");
                }
                break;
            }
            case '5':
                displayQueue(orderQueue);
                break;
            case '6':
                displayStatistics(orderQueue);
                break;
            case '0':
                printf("Terima kasih telah menggunakan sistem manajemen kafe!\n");
                break;
            default:
                printf("Pilihan tidak valid!\n");
        }
    } while (choice != '0');

    // Cleanup
    destroyMenu(menu);
    destroyOrderQueue(orderQueue);

    return 0;
} 