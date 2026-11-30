#include "CityArray.h"

// Global array of cities (static allocation)
City cities[MAX_CITIES];
int cityCount = 0;

// Initialize the data structure
void initializeData() {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].name[0] = '\0';
        cities[i].residents = NULL;
        cities[i].count = 0;
    }
    cityCount = 0;
}

// Find a city by name, return its index or -1 if not found
int findCity(const char *cityName) {
    for (int i = 0; i < cityCount; i++) {
        if (strcmp(cities[i].name, cityName) == 0) {
            return i;
        }
    }
    return -1;
}

// Add a new city
void addCity() {
    if (cityCount >= MAX_CITIES) {
        printf("Cannot add more cities. Maximum limit reached.\n");
        return;
    }
    
    char cityName[MAX_CITY_NAME_LENGTH];
    printf("Enter city name: ");
    fgets(cityName, MAX_CITY_NAME_LENGTH, stdin);
    cityName[strcspn(cityName, "\n")] = '\0'; // Remove trailing newline
    
    // Check if city already exists
    if (findCity(cityName) != -1) {
        printf("City '%s' already exists.\n", cityName);
        return;
    }
    
    // Add the new city
    strcpy(cities[cityCount].name, cityName);
    cities[cityCount].residents = NULL;
    cities[cityCount].count = 0;
    cityCount++;
    
    printf("City '%s' added successfully.\n", cityName);
}

// Add a resident to a city
void addResident() {
    char cityName[MAX_CITY_NAME_LENGTH];
    printf("Enter city name: ");
    fgets(cityName, MAX_CITY_NAME_LENGTH, stdin);
    cityName[strcspn(cityName, "\n")] = '\0'; // Remove trailing newline
    
    int cityIndex = findCity(cityName);
    if (cityIndex == -1) {
        printf("City '%s' not found.\n", cityName);
        return;
    }
    
    char residentName[MAX_NAME_LENGTH];
    printf("Enter resident name: ");
    fgets(residentName, MAX_NAME_LENGTH, stdin);
    residentName[strcspn(residentName, "\n")] = '\0'; // Remove trailing newline
    
    // Create a new resident node
    ResidentNode *newNode = (ResidentNode *)malloc(sizeof(ResidentNode));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    
    strcpy(newNode->name, residentName);
    newNode->next = NULL;
    
    // Add to the linked list
    if (cities[cityIndex].residents == NULL) {
        cities[cityIndex].residents = newNode;
    } else {
        // Add at the end of the list
        ResidentNode *current = cities[cityIndex].residents;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    
    cities[cityIndex].count++;
    printf("Resident '%s' added to '%s' successfully.\n", residentName, cityName);
}

// Delete a city and all its residents
void deleteCity() {
    char cityName[MAX_CITY_NAME_LENGTH];
    printf("Enter city name to delete: ");
    fgets(cityName, MAX_CITY_NAME_LENGTH, stdin);
    cityName[strcspn(cityName, "\n")] = '\0'; // Remove trailing newline
    
    int cityIndex = findCity(cityName);
    if (cityIndex == -1) {
        printf("City '%s' not found.\n", cityName);
        return;
    }
    
    // Free all residents memory
    ResidentNode *current = cities[cityIndex].residents;
    ResidentNode *temp;
    
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    
    // Shift the cities array to remove the deleted city
    for (int i = cityIndex; i < cityCount - 1; i++) {
        strcpy(cities[i].name, cities[i + 1].name);
        cities[i].residents = cities[i + 1].residents;
        cities[i].count = cities[i + 1].count;
    }
    
    // Clear the last city
    cities[cityCount - 1].name[0] = '\0';
    cities[cityCount - 1].residents = NULL;
    cities[cityCount - 1].count = 0;
    
    cityCount--;
    printf("City '%s' and all its residents deleted successfully.\n", cityName);
}

// Display all cities and their residents
void displayAll() {
    if (cityCount == 0) {
        printf("No cities to display.\n");
        return;
    }
    
    printf("\n===== CITIES AND RESIDENTS =====\n");
    for (int i = 0; i < cityCount; i++) {
        printf("\nCity: %s (Residents: %d)\n", cities[i].name, cities[i].count);
        
        if (cities[i].count == 0) {
            printf("  No residents.\n");
        } else {
            ResidentNode *current = cities[i].residents;
            int count = 1;
            
            while (current != NULL) {
                printf("  %d. %s\n", count++, current->name);
                current = current->next;
            }
        }
    }
}

// Display residents of a specific city
void displayCity() {
    char cityName[MAX_CITY_NAME_LENGTH];
    printf("Enter city name: ");
    fgets(cityName, MAX_CITY_NAME_LENGTH, stdin);
    cityName[strcspn(cityName, "\n")] = '\0'; // Remove trailing newline
    
    int cityIndex = findCity(cityName);
    if (cityIndex == -1) {
        printf("City '%s' not found.\n", cityName);
        return;
    }
    
    printf("\n===== RESIDENTS OF %s =====\n", cities[cityIndex].name);
    if (cities[cityIndex].count == 0) {
        printf("No residents in this city.\n");
        return;
    }
    
    ResidentNode *current = cities[cityIndex].residents;
    int count = 1;
    
    while (current != NULL) {
        printf("%d. %s\n", count++, current->name);
        current = current->next;
    }
}

// Show statistics about cities and residents
void countStatistics() {
    int totalResidents = 0;
    
    printf("\n===== STATISTICS =====\n");
    printf("Total number of cities: %d\n", cityCount);
    
    printf("\nResidents per city:\n");
    for (int i = 0; i < cityCount; i++) {
        printf("  %s: %d residents\n", cities[i].name, cities[i].count);
        totalResidents += cities[i].count;
    }
    
    printf("\nTotal number of residents across all cities: %d\n", totalResidents);
}

// Clear the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Clean up all allocated memory
void cleanupMemory() {
    for (int i = 0; i < cityCount; i++) {
        ResidentNode *current = cities[i].residents;
        ResidentNode *temp;
        
        while (current != NULL) {
            temp = current;
            current = current->next;
            free(temp);
        }
        
        cities[i].residents = NULL;
    }
} 