#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

struct StackNode {
    Order order;
    struct StackNode* next;
};

struct Stack {
    StackNode* top;
};

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

void pushOrder(Stack* stack, Order order) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    newNode->order = order;
    newNode->next = stack->top;
    stack->top = newNode;
}

Order* popOrder(Stack* stack) {
    if (isStackEmpty(stack)) {
        return NULL;
    }

    StackNode* temp = stack->top;
    Order* order = (Order*)malloc(sizeof(Order));
    *order = temp->order;
    stack->top = temp->next;
    free(temp);
    return order;
}

Order* peekOrder(Stack* stack) {
    if (isStackEmpty(stack)) {
        return NULL;
    }
    return &(stack->top->order);
}

int isStackEmpty(Stack* stack) {
    return stack->top == NULL;
}

void destroyStack(Stack* stack) {
    while (!isStackEmpty(stack)) {
        StackNode* temp = stack->top;
        stack->top = temp->next;
        free(temp);
    }
    free(stack);
} 