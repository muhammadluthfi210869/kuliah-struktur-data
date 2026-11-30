#include "CityList.h"

// Global head pointer for city list
CityAddress cityListHead = NULL;

// Initialize the city list
void initializeCityList() {
    cityListHead = NULL;
}

// Create a new city node
CityAddress createCity(const char* name) {
    CityAddress newCity = (CityAddress)malloc(sizeof(CityNode));
    if (newCity != NULL) {
        strcpy(newCity->name, name);
        newCity->residents = NULL;
        newCity->next = NULL;
        newCity->residentCount = 0;
    }
    return newCity;
}

// Add a city to the list
void addCity(const char* name) {
    // Check if city already exists
    if (findCity(name) != NULL) {
        printf("Kota %s sudah ada dalam sistem.\n", name);
        return;
    }
    
    CityAddress newCity = createCity(name);
    if (newCity == NULL) {
        printf("Alokasi memori gagal!\n");
        return;
    }
    
    // Add to the end of the list
    if (cityListHead == NULL) {
        cityListHead = newCity;
    } else {
        CityAddress current = cityListHead;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newCity;
    }
    
    printf("Kota %s berhasil ditambahkan.\n", name);
}

// Find a city by name
CityAddress findCity(const char* name) {
    CityAddress current = cityListHead;
    
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

// Remove a city and all its residents
void removeCity(const char* name) {
    if (cityListHead == NULL) {
        printf("Tidak ada kota dalam sistem.\n");
        return;
    }
    
    CityAddress prev = NULL;
    CityAddress current = cityListHead;
    
    // Find the city
    while (current != NULL && strcmp(current->name, name) != 0) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Kota %s tidak ditemukan.\n", name);
        return;
    }
    
    // Free all residents memory
    ResidentAddress residentCurrent = current->residents;
    ResidentAddress residentTemp;
    
    while (residentCurrent != NULL) {
        residentTemp = residentCurrent;
        residentCurrent = residentCurrent->next;
        free(residentTemp);
    }
    
    // Remove city from the list
    if (prev == NULL) {
        cityListHead = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    printf("Kota %s beserta semua penduduknya berhasil dihapus.\n", name);
}

// Display all cities and their residents
void displayAllCities() {
    if (cityListHead == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    printf("\n=== DAFTAR KOTA DAN PENDUDUK ===\n");
    CityAddress currentCity = cityListHead;
    int cityNum = 1;
    
    while (currentCity != NULL) {
        printf("\n%d. Kota: %s (Penduduk: %d)\n", cityNum++, currentCity->name, currentCity->residentCount);
        
        if (currentCity->residentCount == 0) {
            printf("   Tidak ada penduduk di kota ini.\n");
        } else {
            ResidentAddress currentResident = currentCity->residents;
            int residentNum = 1;
            
            while (currentResident != NULL) {
                printf("   %d.%d. %s\n", cityNum-1, residentNum++, currentResident->name);
                currentResident = currentResident->next;
            }
        }
        
        currentCity = currentCity->next;
    }
}

// Display residents of a specific city
void displayCity(const char* name) {
    CityAddress city = findCity(name);
    if (city == NULL) {
        printf("Kota %s tidak ditemukan.\n", name);
        return;
    }
    
    printf("\n=== PENDUDUK KOTA %s ===\n", city->name);
    
    if (city->residentCount == 0) {
        printf("Tidak ada penduduk di kota ini.\n");
        return;
    }
    
    ResidentAddress current = city->residents;
    int num = 1;
    
    while (current != NULL) {
        printf("%d. %s\n", num++, current->name);
        current = current->next;
    }
}

// Create a new resident node
ResidentAddress createResident(const char* name) {
    ResidentAddress newResident = (ResidentAddress)malloc(sizeof(ResidentNode));
    if (newResident != NULL) {
        strcpy(newResident->name, name);
        newResident->next = NULL;
    }
    return newResident;
}

// Add a resident to a city
void addResident(const char* cityName, const char* residentName) {
    CityAddress city = findCity(cityName);
    if (city == NULL) {
        printf("Kota %s tidak ditemukan.\n", cityName);
        return;
    }
    
    ResidentAddress newResident = createResident(residentName);
    if (newResident == NULL) {
        printf("Alokasi memori gagal!\n");
        return;
    }
    
    // Add to the end of the resident list
    if (city->residents == NULL) {
        city->residents = newResident;
    } else {
        ResidentAddress current = city->residents;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newResident;
    }
    
    city->residentCount++;
    printf("Penduduk %s berhasil ditambahkan ke kota %s.\n", residentName, cityName);
}

// Remove a resident from a city
void removeResident(const char* cityName, const char* residentName) {
    CityAddress city = findCity(cityName);
    if (city == NULL) {
        printf("Kota %s tidak ditemukan.\n", cityName);
        return;
    }
    
    if (city->residents == NULL) {
        printf("Tidak ada penduduk di kota %s.\n", cityName);
        return;
    }
    
    ResidentAddress prev = NULL;
    ResidentAddress current = city->residents;
    
    // Find the resident
    while (current != NULL && strcmp(current->name, residentName) != 0) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Penduduk %s tidak ditemukan di kota %s.\n", residentName, cityName);
        return;
    }
    
    // Remove resident from the list
    if (prev == NULL) {
        city->residents = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    city->residentCount--;
    printf("Penduduk %s berhasil dihapus dari kota %s.\n", residentName, cityName);
}

// Find a resident in all cities
void findResident(const char* name) {
    if (cityListHead == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    printf("\n=== HASIL PENCARIAN PENDUDUK: %s ===\n", name);
    
    int found = 0;
    CityAddress currentCity = cityListHead;
    
    while (currentCity != NULL) {
        ResidentAddress currentResident = currentCity->residents;
        
        while (currentResident != NULL) {
            if (strcmp(currentResident->name, name) == 0) {
                printf("Ditemukan di kota: %s\n", currentCity->name);
                found = 1;
            }
            currentResident = currentResident->next;
        }
        
        currentCity = currentCity->next;
    }
    
    if (!found) {
        printf("Penduduk %s tidak ditemukan di kota manapun.\n", name);
    }
}

// Calculate city and resident statistics
void calculateStatistics() {
    if (cityListHead == NULL) {
        printf("Tidak ada data kota dalam sistem.\n");
        return;
    }
    
    int totalCities = 0;
    int totalResidents = 0;
    CityAddress current = cityListHead;
    
    while (current != NULL) {
        totalCities++;
        totalResidents += current->residentCount;
        current = current->next;
    }
    
    printf("\n=== STATISTIK SISTEM ===\n");
    printf("Total kota: %d\n", totalCities);
    printf("Total penduduk: %d\n", totalResidents);
    
    printf("\nJumlah penduduk per kota:\n");
    current = cityListHead;
    while (current != NULL) {
        printf("- %s: %d penduduk\n", current->name, current->residentCount);
        current = current->next;
    }
}

// Save data to a file
void saveToFile(const char* fileName) {
    FILE* file = fopen(fileName, "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk penulisan.\n");
        return;
    }
    
    CityAddress currentCity = cityListHead;
    
    while (currentCity != NULL) {
        fprintf(file, "K:%s\n", currentCity->name);
        
        ResidentAddress currentResident = currentCity->residents;
        while (currentResident != NULL) {
            fprintf(file, "P:%s\n", currentResident->name);
            currentResident = currentResident->next;
        }
        
        currentCity = currentCity->next;
    }
    
    fclose(file);
    printf("Data berhasil disimpan ke file %s.\n", fileName);
}

// Load data from a file
void loadFromFile(const char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Gagal membuka file %s. File mungkin tidak ada.\n", fileName);
        return;
    }
    
    // Clean up existing data
    cleanupMemory();
    
    char buffer[MAX_NAME_LENGTH + 3]; // +3 for "K:" or "P:" and '\n'
    char currentCity[MAX_NAME_LENGTH] = "";
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline
        
        if (buffer[0] == 'K' && buffer[1] == ':') {
            // This is city data
            strcpy(currentCity, buffer + 2); // Skip "K:"
            addCity(currentCity);
        } else if (buffer[0] == 'P' && buffer[1] == ':' && currentCity[0] != '\0') {
            // This is resident data
            char residentName[MAX_NAME_LENGTH];
            strcpy(residentName, buffer + 2); // Skip "P:"
            addResident(currentCity, residentName);
        }
    }
    
    fclose(file);
    printf("Data berhasil dimuat dari file %s.\n", fileName);
}

// Clean up all allocated memory
void cleanupMemory() {
    CityAddress currentCity = cityListHead;
    CityAddress tempCity;
    
    while (currentCity != NULL) {
        // Free all residents
        ResidentAddress currentResident = currentCity->residents;
        ResidentAddress tempResident;
        
        while (currentResident != NULL) {
            tempResident = currentResident;
            currentResident = currentResident->next;
            free(tempResident);
        }
        
        // Free the city
        tempCity = currentCity;
        currentCity = currentCity->next;
        free(tempCity);
    }
    
    cityListHead = NULL;
    printf("Semua memori telah dibersihkan.\n");
} 