#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "order_queue.h"
#include "stack.h"

struct OrderQueue {
    Order* front;
    Order* rear;
    int orderIdCounter;
    float totalRevenue;
    int totalCompletedOrders;
    Stack* undoStack;
};

OrderQueue* createOrderQueue() {
    OrderQueue* queue = (OrderQueue*)malloc(sizeof(OrderQueue));
    queue->front = NULL;
    queue->rear = NULL;
    queue->orderIdCounter = 1;
    queue->totalRevenue = 0;
    queue->totalCompletedOrders = 0;
    queue->undoStack = createStack();
    return queue;
}

void enqueueOrder(OrderQueue* queue, MenuItem* menuItem) {
    if (menuItem == NULL) {
        printf("Menu item tidak ditemukan!\n");
        return;
    }

    Order* newOrder = (Order*)malloc(sizeof(Order));
    newOrder->order_id = queue->orderIdCounter++;
    newOrder->menu_item_id = menuItem->id;
    strcpy(newOrder->menu_item_name, menuItem->name);
    newOrder->price = menuItem->price;
    newOrder->prep_time = menuItem->prep_time;
    newOrder->order_time = time(NULL);
    newOrder->next = NULL;

    // Push ke Stack untuk fitur undo
    pushOrder(queue->undoStack, *newOrder);

    if (queue->rear == NULL) {
        queue->front = queue->rear = newOrder;
    } else {
        queue->rear->next = newOrder;
        queue->rear = newOrder;
    }

    printf("Pesanan #%d ditambahkan ke antrian!\n", newOrder->order_id);
}

Order* dequeueOrder(OrderQueue* queue) {
    if (queue->front == NULL) {
        printf("Antrian kosong!\n");
        return NULL;
    }

    Order* order = queue->front;
    queue->front = queue->front->next;
    
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    queue->totalRevenue += order->price;
    queue->totalCompletedOrders++;
    
    printf("Pesanan #%d (%s) selesai diproses!\n", 
           order->order_id, order->menu_item_name);
    
    Order* result = (Order*)malloc(sizeof(Order));
    *result = *order;
    free(order);
    return result;
}

void displayQueue(OrderQueue* queue) {
    system("cls");
    printf("\n=== ANTRIAN PESANAN ===\n");
    if (queue->front == NULL) {
        printf("Antrian kosong!\n");
        return;
    }

    Order* current = queue->front;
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

void cancelOrder(OrderQueue* queue, int orderId) {
    if (queue->front == NULL) {
        printf("Antrian kosong!\n");
        return;
    }

    Order* prev = NULL;
    Order* current = queue->front;
    while (current != NULL && current->order_id != orderId) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Pesanan tidak ditemukan dalam antrian!\n");
        return;
    }

    if (prev == NULL) {
        queue->front = current->next;
    } else {
        prev->next = current->next;
    }

    if (current == queue->rear) {
        queue->rear = prev;
    }

    printf("Pesanan #%d (%s) dibatalkan!\n", 
           current->order_id, current->menu_item_name);

    free(current);
}

void getStatistics(OrderQueue* queue, int* totalOrders, float* totalRevenue) {
    *totalOrders = queue->totalCompletedOrders;
    *totalRevenue = queue->totalRevenue;
}

void destroyOrderQueue(OrderQueue* queue) {
    while (queue->front != NULL) {
        Order* temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    
    destroyStack(queue->undoStack);
    free(queue);
}

Stack* getUndoStack(OrderQueue* queue) {
    return queue->undoStack;
} 