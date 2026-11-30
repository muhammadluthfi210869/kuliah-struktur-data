#ifndef QUEUE_H
#define QUEUE_H

typedef struct Anggota {
    char nama[50];
    int prioritas; // 1: dosen, 2: mahasiswa, 3: umum
} Anggota;

typedef struct PeminjamNode {
    Anggota data;
    struct PeminjamNode* next;
} PeminjamNode;

typedef struct {
    PeminjamNode* front;
} PriorityQueue;

void initQueue(PriorityQueue* q);
void enqueue(PriorityQueue* q, Anggota a);
Anggota dequeue(PriorityQueue* q);
int isQueueEmpty(PriorityQueue* q);
void printQueue(PriorityQueue* q);
void freeQueue(PriorityQueue* q);

#endif