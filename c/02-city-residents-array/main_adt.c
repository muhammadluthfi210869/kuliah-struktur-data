#include "CityArray.h"

int main() {
    int choice;
    
    initializeData();
    
    do {
        printf("\n===== CITY RESIDENTS MANAGEMENT SYSTEM (ADT) =====\n");
        printf("1. Add a new city\n");
        printf("2. Add a resident to a city\n");
        printf("3. Delete a city\n");
        printf("4. Display all cities and residents\n");
        printf("5. Display residents of a specific city\n");
        printf("6. Show statistics\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addCity();
                break;
            case 2:
                addResident();
                break;
            case 3:
                deleteCity();
                break;
            case 4:
                displayAll();
                break;
            case 5:
                displayCity();
                break;
            case 6:
                countStatistics();
                break;
            case 0:
                printf("Exiting program. Goodbye!\n");
                cleanupMemory();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
} 