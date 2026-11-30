#ifndef ORDER_QUEUE_H
#define ORDER_QUEUE_H

#include "menu.h"
#include "stack.h"
#include "common.h"

typedef struct OrderQueue OrderQueue;

// Membuat queue baru
OrderQueue* createOrderQueue();

// Menambah pesanan ke queue
void enqueueOrder(OrderQueue* queue, MenuItem* menuItem);

// Mengambil pesanan dari queue
Order* dequeueOrder(OrderQueue* queue);

// Menampilkan antrian pesanan
void displayQueue(OrderQueue* queue);

// Membatalkan pesanan dengan ID tertentu
void cancelOrder(OrderQueue* queue, int orderId);

// Mendapatkan statistik
void getStatistics(OrderQueue* queue, int* totalOrders, float* totalRevenue);

// Mendapatkan stack untuk undo
Stack* getUndoStack(OrderQueue* queue);

// Membersihkan memori queue
void destroyOrderQueue(OrderQueue* queue);

#endif // ORDER_QUEUE_H 