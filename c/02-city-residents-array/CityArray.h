#ifndef CITYARRAY_H
#define CITYARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 10
#define MAX_NAME_LENGTH 50
#define MAX_CITY_NAME_LENGTH 30

// Forward declaration for ResidentNode
typedef struct ResidentNode ResidentNode;

// Structure for resident node (used in linked list)
struct ResidentNode {
    char name[MAX_NAME_LENGTH];
    ResidentNode *next;
};

// Structure for city (used in static array)
typedef struct {
    char name[MAX_CITY_NAME_LENGTH];
    ResidentNode *residents;  // Head of linked list for residents
    int count;                // Number of residents
} City;

// Function declarations

// City operations
void initializeData();
int findCity(const char *cityName);
void addCity();
void deleteCity();
void displayAll();
void displayCity();

// Resident operations
void addResident();
void countStatistics();

// Helper functions
void clearInputBuffer();
void cleanupMemory();

#endif 