#ifndef CITYLIST_H
#define CITYLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ElmtList.h"

#define MAX_NAME_LENGTH 50

// Forward declaration
typedef struct TCityNode *CityAddress;
typedef struct TResidentNode *ResidentAddress;

// Resident Node Structure
typedef struct TResidentNode {
    char name[MAX_NAME_LENGTH];
    ResidentAddress next;
} ResidentNode;

// City Node Structure
typedef struct TCityNode {
    char name[MAX_NAME_LENGTH];
    ResidentAddress residents;
    CityAddress next;
    int residentCount;
} CityNode;

// City List Operations
void initializeCityList();
CityAddress createCity(const char* name);
void addCity(const char* name);
void removeCity(const char* name);
CityAddress findCity(const char* name);
void displayAllCities();
void displayCity(const char* name);
void cleanupMemory();

// Resident List Operations
ResidentAddress createResident(const char* name);
void addResident(const char* cityName, const char* residentName);
void removeResident(const char* cityName, const char* residentName);
void findResident(const char* name);
void calculateStatistics();
void saveToFile(const char* fileName);
void loadFromFile(const char* fileName);

#endif 