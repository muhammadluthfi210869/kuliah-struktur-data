#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initQueue(PriorityQueue* q) {
    q->front = NULL;
}

void enqueue(PriorityQueue* q, Anggota a) {
    PeminjamNode* newNode = (PeminjamNode*)malloc(sizeof(PeminjamNode));
    newNode->data = a;
    newNode->next = NULL;

    if (q->front == NULL || a.prioritas < q->front->data.prioritas) {
        newNode->next = q->front;
        q->front = newNode;
    } else {
        PeminjamNode* current = q->front;
        while (current->next != NULL && current->next->data.prioritas <= a.prioritas) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

Anggota dequeue(PriorityQueue* q) {
    if (isQueueEmpty(q)) {
        Anggota empty = {"", -1};
        return empty;
    }
    PeminjamNode* temp = q->front;
    Anggota data = temp->data;
    q->front = q->front->next;
    free(temp);
    return data;
}

int isQueueEmpty(PriorityQueue* q) {
    return q->front == NULL;
}

void printQueue(PriorityQueue* q) {
    PeminjamNode* current = q->front;
    while (current != NULL) {
        printf("%s (%d) -> ", current->data.nama, current->data.prioritas);
        current = current->next;
    }
    printf("NULL\n");
}

void freeQueue(PriorityQueue* q) {
    while (!isQueueEmpty(q)) {
        dequeue(q);
    }
}