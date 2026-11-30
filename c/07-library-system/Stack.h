#ifndef STACK_H
#define STACK_H

typedef struct Aktivitas {
    char deskripsi[100];
    struct Aktivitas* next;
} Aktivitas;

typedef struct {
    Aktivitas* top;
} Stack;

void initStack(Stack* s);
void push(Stack* s, const char* desc);
void pop(Stack* s);
void printStack(Stack* s);
void freeStack(Stack* s);

#endif