#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "menu.h"

struct MenuList {
    MenuItem* head;
};

MenuList* createMenu() {
    MenuList* menu = (MenuList*)malloc(sizeof(MenuList));
    menu->head = NULL;
    return menu;
}

void addMenuItem(MenuList* menu, int id, const char* name, float price, int prep_time) {
    MenuItem* newItem = (MenuItem*)malloc(sizeof(MenuItem));
    newItem->id = id;
    strcpy(newItem->name, name);
    newItem->price = price;
    newItem->prep_time = prep_time;
    newItem->next = menu->head;
    menu->head = newItem;
}

void displayMenu(MenuList* menu) {
    system("cls");
    printf("\n=== MENU KAFE ===\n");
    printf("ID  | %-20s | %-10s | %s\n", "Nama", "Harga", "Waktu Prep (menit)");
    printf("------------------------------------------------\n");
    MenuItem* current = menu->head;
    while (current != NULL) {
        printf("%-3d | %-20s | Rp.%-7.0f | %d\n", 
               current->id, current->name, current->price, current->prep_time);
        current = current->next;
    }
}

MenuItem* findMenuItem(MenuList* menu, int id) {
    MenuItem* current = menu->head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void destroyMenu(MenuList* menu) {
    MenuItem* current = menu->head;
    while (current != NULL) {
        MenuItem* temp = current;
        current = current->next;
        free(temp);
    }
    free(menu);
} 