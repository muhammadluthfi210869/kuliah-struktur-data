#include <stdio.h>
#include "student_list.h"
#include "student_list.c"

int main() {
    // Create two lists
    List L1, L2;
    createList(&L1);
    createList(&L2);

    // Insert some students into L1 (sorted by name)
    printf("Inserting students into L1...\n");
    insertSorted(&L1, "Budi", 85.5);
    insertSorted(&L1, "Ani", 75.0);
    insertSorted(&L1, "Dedi", 90.0);
    insertSorted(&L1, "Citra", 65.5);
    insertSorted(&L1, "Budi", 82.0);  // Duplicate name

    // Print L1 (sorted by name)
    printf("\nOriginal L1 (with duplicate):\n");
    printList(L1);

    // Remove duplicates from L1
    printf("Removing duplicates from L1...\n");
    removeDuplicateNames(&L1);
    printf("\nL1 after removing duplicates:\n");
    printList(L1);

    // Print L1 sorted by score
    printf("\nL1 sorted by score:\n");
    printListByScore(L1);

    // Count elements in L1
    printf("Number of students in L1: %d\n", countElements(L1));

    // Copy students with score > 70 to L2
    printf("\nCopying students with score > 70 to L2...\n");
    copyAboveScore(&L1, &L2, 70.0);
    printf("\nStudents in L2 (score > 70):\n");
    printList(L2);

    // Clean up
    destroyList(&L1);
    destroyList(&L2);

    return 0;
}