#ifndef STACK_H
#define STACK_H

#include "common.h"

typedef struct StackNode StackNode;
typedef struct Stack Stack;

// Membuat stack baru
Stack* createStack();

// Push order ke stack
void pushOrder(Stack* stack, Order order);

// Pop order dari stack
Order* popOrder(Stack* stack);

// Peek order teratas
Order* peekOrder(Stack* stack);

// Cek apakah stack kosong
int isStackEmpty(Stack* stack);

// Membersihkan memori stack
void destroyStack(Stack* stack);

#endif // STACK_H 