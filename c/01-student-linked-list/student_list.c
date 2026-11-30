#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student_list.h"

// Creator/Constructor
void createList(List* list) {
    list->head = NULL;
    list->size = 0;
}

// Destructor
void destroyList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
    list->size = 0;
}

// Validator
bool isEmpty(List list) {
    return list.head == NULL;
}

bool isNameExists(List list, const char* name) {
    Node* current = list.head;
    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// Getter/Setter
Student getStudent(Node* node) {
    return node->data;
}

void setStudent(Node* node, const char* name, float score) {
    strncpy(node->data.name, name, sizeof(node->data.name) - 1);
    node->data.name[sizeof(node->data.name) - 1] = '\0';
    node->data.uts_score = score;
}

// Print Object
void printList(List list) {
    if (isEmpty(list)) {
        printf("List is empty\n");
        return;
    }

    Node* current = list.head;
    printf("\nStudent List (sorted by name):\n");
    printf("%-30s %s\n", "Name", "UTS Score");
    printf("----------------------------------------\n");
    while (current != NULL) {
        printf("%-30s %.2f\n", current->data.name, current->data.uts_score);
        current = current->next;
    }
    printf("\n");
}

void printListByScore(List list) {
    if (isEmpty(list)) {
        printf("List is empty\n");
        return;
    }

    // Copy nodes to array for sorting
    Node** nodes = (Node**)malloc(list.size * sizeof(Node*));
    Node* current = list.head;
    int i = 0;

    while (current != NULL) {
        nodes[i++] = current;
        current = current->next;
    }

    // Sort by score (descending)
    for (i = 0; i < list.size - 1; i++) {
        for (int j = 0; j < list.size - i - 1; j++) {
            if (nodes[j]->data.uts_score < nodes[j + 1]->data.uts_score) {
                Node* temp = nodes[j];
                nodes[j] = nodes[j + 1];
                nodes[j + 1] = temp;
            }
        }
    }

    // Print sorted list
    printf("\nStudent List (sorted by score - descending):\n");
    printf("%-30s %s\n", "Name", "UTS Score");
    printf("----------------------------------------\n");
    for (i = 0; i < list.size; i++) {
        printf("%-30s %.2f\n", nodes[i]->data.name, nodes[i]->data.uts_score);
    }
    printf("\n");

    free(nodes);
}

// Additional functions
Node* createNode(const char* name, float score) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode != NULL) {
        setStudent(newNode, name, score);
        newNode->next = NULL;
    }
    return newNode;
}

void insertSorted(List* list, const char* name, float score) {
    Node* newNode = createNode(name, score);
    if (newNode == NULL) return;

    if (isEmpty(*list) || strcmp(name, list->head->data.name) < 0) {
        newNode->next = list->head;
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL && strcmp(name, current->next->data.name) > 0) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    list->size++;
}

void copyAboveScore(List* source, List* dest, float threshold) {
    Node* current = source->head;
    while (current != NULL) {
        if (current->data.uts_score > threshold) {
            insertSorted(dest, current->data.name, current->data.uts_score);
        }
        current = current->next;
    }
}

void removeDuplicateNames(List* list) {
    if (isEmpty(*list) || list->head->next == NULL) return;

    Node* current = list->head;
    while (current != NULL) {
        Node* runner = current;
        while (runner->next != NULL) {
            if (strcmp(current->data.name, runner->next->data.name) == 0) {
                Node* temp = runner->next;
                runner->next = runner->next->next;
                free(temp);
                list->size--;
            } else {
                runner = runner->next;
            }
        }
        current = current->next;
    }
}

int countElements(List list) {
    return list.size;
}