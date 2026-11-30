#ifndef MENU_H
#define MENU_H

typedef struct MenuItem {
    int id;
    char name[50];
    float price;
    int prep_time;
    struct MenuItem* next;
} MenuItem;

typedef struct MenuList MenuList;

// Membuat list menu baru
MenuList* createMenu();

// Menambahkan item ke menu
void addMenuItem(MenuList* menu, int id, const char* name, float price, int prep_time);

// Menampilkan menu
void displayMenu(MenuList* menu);

// Mencari item menu berdasarkan ID
MenuItem* findMenuItem(MenuList* menu, int id);

// Membersihkan memori menu
void destroyMenu(MenuList* menu);

#endif // MENU_H 