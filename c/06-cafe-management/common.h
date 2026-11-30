#ifndef COMMON_H
#define COMMON_H

#include <time.h>

typedef struct Order {
    int order_id;
    int menu_item_id;
    char menu_item_name[50];
    float price;
    int prep_time;
    time_t order_time;
    struct Order* next;
} Order;

#endif // COMMON_H 