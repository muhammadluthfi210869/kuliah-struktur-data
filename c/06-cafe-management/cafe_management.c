#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

// Struktur untuk item menu
typedef struct MenuItem {
    int id;
    char name[50];
    float price;
    int prep_time; // Waktu preparasi dalam menit
    struct MenuItem* next;
} MenuItem;

// Struktur untuk pesanan
typedef struct Order {
    int order_id;
    int menu_item_id;
    char menu_item_name[50];
    float price;
    int prep_time;
    time_t order_time;
    struct Order* next;
} Order;

// Struktur untuk Stack (Undo)
typedef struct StackNode {
    Order order;
    struct StackNode* next;
} StackNode;

// Variabel global
MenuItem* menuHead = NULL;
Order* queueFront = NULL;
Order* queueRear = NULL;
StackNode* stackTop = NULL;
int orderIdCounter = 1;
float totalRevenue = 0;
int totalCompletedOrders = 0;

// Fungsi untuk menu
void addMenuItem(int id, const char* name, float price, int prep_time) {
    MenuItem* newItem = (MenuItem*)malloc(sizeof(MenuItem));
    newItem->id = id;
    strcpy(newItem->name, name);
    newItem->price = price;
    newItem->prep_time = prep_time;
    newItem->next = menuHead;
    menuHead = newItem;
}

void initializeMenu() {
    addMenuItem(1, "Espresso", 25000, 3);
    addMenuItem(2, "Cappuccino", 35000, 5);
    addMenuItem(3, "Latte", 35000, 5);
    addMenuItem(4, "Mocha", 40000, 6);
    addMenuItem(5, "Croissant", 30000, 2);
    addMenuItem(6, "Chocolate Cake", 45000, 1);
}

void displayMenu() {
    system("cls");
    printf("\n=== MENU KAFE ===\n");
    printf("ID  | %-20s | %-10s | %s\n", "Nama", "Harga", "Waktu Prep (menit)");
    printf("------------------------------------------------\n");
    MenuItem* current = menuHead;
    while (current != NULL) {
        printf("%-3d | %-20s | Rp.%-7.0f | %d\n", 
               current->id, current->name, current->price, current->prep_time);
        current = current->next;
    }
}

// Fungsi untuk Queue
void enqueueOrder(int menu_item_id) {
    MenuItem* menuItem = menuHead;
    while (menuItem != NULL && menuItem->id != menu_item_id) {
        menuItem = menuItem->next;
    }
    
    if (menuItem == NULL) {
        printf("Menu item tidak ditemukan!\n");
        return;
    }

    Order* newOrder = (Order*)malloc(sizeof(Order));
    newOrder->order_id = orderIdCounter++;
    newOrder->menu_item_id = menu_item_id;
    strcpy(newOrder->menu_item_name, menuItem->name);
    newOrder->price = menuItem->price;
    newOrder->prep_time = menuItem->prep_time;
    newOrder->order_time = time(NULL);
    newOrder->next = NULL;

    // Push ke Stack untuk fitur undo
    StackNode* stackNode = (StackNode*)malloc(sizeof(StackNode));
    stackNode->order = *newOrder;
    stackNode->next = stackTop;
    stackTop = stackNode;

    if (queueRear == NULL) {
        queueFront = queueRear = newOrder;
    } else {
        queueRear->next = newOrder;
        queueRear = newOrder;
    }

    printf("Pesanan #%d ditambahkan ke antrian!\n", newOrder->order_id);
}

Order* dequeueOrder() {
    if (queueFront == NULL) {
        printf("Antrian kosong!\n");
        return NULL;
    }

    Order* order = queueFront;
    queueFront = queueFront->next;
    
    if (queueFront == NULL) {
        queueRear = NULL;
    }

    totalRevenue += order->price;
    totalCompletedOrders++;
    
    printf("Pesanan #%d (%s) selesai diproses!\n", 
           order->order_id, order->menu_item_name);
    
    free(order);
    return order;
}

// Fungsi untuk Stack (Undo)
void undoLastOrder() {
    if (stackTop == NULL) {
        printf("Tidak ada pesanan yang dapat dibatalkan!\n");
        return;
    }

    // Cari dan hapus pesanan dari queue
    if (queueFront == NULL) {
        printf("Antrian kosong, tidak dapat membatalkan pesanan!\n");
        return;
    }

    Order* prev = NULL;
    Order* current = queueFront;
    while (current != NULL && current->order_id != stackTop->order.order_id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Pesanan tidak ditemukan dalam antrian!\n");
        return;
    }

    if (prev == NULL) {
        queueFront = current->next;
    } else {
        prev->next = current->next;
    }

    if (current == queueRear) {
        queueRear = prev;
    }

    printf("Pesanan #%d (%s) dibatalkan!\n", 
           stackTop->order.order_id, stackTop->order.menu_item_name);

    StackNode* temp = stackTop;
    stackTop = stackTop->next;
    free(temp);
    free(current);
}

void displayQueue() {
    system("cls");
    printf("\n=== ANTRIAN PESANAN ===\n");
    if (queueFront == NULL) {
        printf("Antrian kosong!\n");
        return;
    }

    Order* current = queueFront;
    int totalWaitTime = 0;
    printf("Order ID | %-20s | %-10s | Waktu Tunggu\n", "Item", "Harga");
    printf("------------------------------------------------\n");
    
    while (current != NULL) {
        printf("#%-7d | %-20s | Rp.%-7.0f | %d menit\n",
               current->order_id, current->menu_item_name, 
               current->price, totalWaitTime + current->prep_time);
        totalWaitTime += current->prep_time;
        current = current->next;
    }
    
    printf("\nEstimasi waktu total: %d menit\n", totalWaitTime);
}

void displayStatistics() {
    system("cls");
    printf("\n=== STATISTIK KAFE ===\n");
    printf("Total pesanan selesai: %d\n", totalCompletedOrders);
    printf("Total pendapatan: Rp.%.0f\n", totalRevenue);
}

int main() {
    initializeMenu();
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
                displayMenu();
                break;
            case '2': {
                displayMenu();
                int menuId;
                printf("\nMasukkan ID menu yang dipesan: ");
                scanf("%d", &menuId);
                enqueueOrder(menuId);
                break;
            }
            case '3':
                dequeueOrder();
                break;
            case '4':
                undoLastOrder();
                break;
            case '5':
                displayQueue();
                break;
            case '6':
                displayStatistics();
                break;
            case '0':
                printf("Terima kasih telah menggunakan sistem manajemen kafe!\n");
                break;
            default:
                printf("Pilihan tidak valid!\n");
        }
    } while (choice != '0');

    // Cleanup memory
    while (menuHead != NULL) {
        MenuItem* temp = menuHead;
        menuHead = menuHead->next;
        free(temp);
    }
    while (queueFront != NULL) {
        Order* temp = queueFront;
        queueFront = queueFront->next;
        free(temp);
    }
    while (stackTop != NULL) {
        StackNode* temp = stackTop;
        stackTop = stackTop->next;
        free(temp);
    }

    return 0;
} 