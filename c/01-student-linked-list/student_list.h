#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include <stdbool.h>

// Node structure for student data
typedef struct {
    char name[50];
    float uts_score;
} Student;

typedef struct Node {
    Student data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} List;

// Creator/Constructor
void createList(List* list);

// Destructor
void destroyList(List* list);

// Validator
bool isEmpty(List list);
bool isNameExists(List list, const char* name);

// Getter/Setter
Student getStudent(Node* node);
void setStudent(Node* node, const char* name, float score);

// Print Object
void printList(List list);
void printListByScore(List list);

// Additional functions
Node* createNode(const char* name, float score);
void insertSorted(List* list, const char* name, float score);
void copyAboveScore(List* source, List* dest, float threshold);
void removeDuplicateNames(List* list);
int countElements(List list);

#endif // STUDENT_LIST_H