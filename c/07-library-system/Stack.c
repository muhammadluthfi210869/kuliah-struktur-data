#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initStack(Stack* s) {
    s->top = NULL;
}

void push(Stack* s, const char* desc) {
    Aktivitas* newNode = (Aktivitas*)malloc(sizeof(Aktivitas));
    strcpy(newNode->deskripsi, desc);
    newNode->next = s->top;
    s->top = newNode;
}

void pop(Stack* s) {
    if (s->top == NULL) return;
    Aktivitas* temp = s->top;
    s->top = s->top->next;
    free(temp);
}

void printStack(Stack* s) {
    Aktivitas* current = s->top;
    while (current != NULL) {
        printf("%s\n", current->deskripsi);
        current = current->next;
    }
}

void freeStack(Stack* s) {
    while (s->top != NULL) {
        pop(s);
    }
}