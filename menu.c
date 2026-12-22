/* Module 1: Menu and stock management */
#include "common.h"

void loadMenu(FoodItem *menu, int *n) {
    static const FoodItem defaults[] = {
        {1, "Idli",          "Breakfast", 30, 20},
        {2, "Masala Dosa",   "Breakfast", 60, 10},
        {3, "Veg Meals",     "Lunch",     90, 15},
        {4, "Veg Biryani",   "Lunch",    110,  8},
        {5, "Tea",           "Drinks",    15, 50},
        {6, "Coffee",        "Drinks",    20, 40}
    };
    FILE *fp = fopen(MENU_FILE, "rb");
    if (fp != NULL) {
        *n = (int)fread(menu, sizeof(FoodItem), MAX_ITEMS, fp);
        fclose(fp);
    }
    if (*n == 0) {                       /* first run */
        *n = sizeof defaults / sizeof defaults[0];
        memcpy(menu, defaults, sizeof defaults);
        saveMenu(menu, *n);
    }
}

void saveMenu(const FoodItem *menu, int n) {
    FILE *fp = fopen(MENU_FILE, "wb");
    if (fp == NULL) { printf("Could not save menu.\n"); return; }
    fwrite(menu, sizeof(FoodItem), n, fp);
    fclose(fp);
}

void displayMenu(const FoodItem *menu, int n) {
    register int i;
    printf("\n%-4s %-20s %-10s %8s %6s\n", "ID", "Item", "Category", "Price", "Stock");
    for (i = 0; i < n; i++) {
        const FoodItem *p = menu + i;
        printf("%-4d %-20s %-10s %8.2f ", p->id, p->name, p->category, p->price);
        if (p->stock > 0) printf("%6d\n", p->stock);
        else printf("SOLD OUT\n");
    }
}

FoodItem *findItem(FoodItem *menu, int n, int id) {
    register int i;
    for (i = 0; i < n; i++)
        if ((menu + i)->id == id) return menu + i;
    return NULL;
}

void addItem(FoodItem *menu, int *n) {
    FoodItem *p;
    if (*n >= MAX_ITEMS) { printf("Menu is full.\n"); return; }
    p = menu + *n;
    memset(p, 0, sizeof *p);
    p->id = *n + 1;
    readText("Item name: ", p->name, sizeof p->name);
    readText("Category: ", p->category, sizeof p->category);
    p->price = readFloat("Price: ", 1);
    p->stock = readInt("Stock: ", 0, 1000);
    (*n)++;
    saveMenu(menu, *n);
    printf("Item added with ID %d.\n", p->id);
}

void updateStock(FoodItem *menu, int n) {
    FoodItem *p;
    displayMenu(menu, n);
    p = findItem(menu, n, readInt("Item ID: ", 1, n));
    if (p == NULL) return;
    p->stock = readInt("New stock: ", 0, 1000);
    saveMenu(menu, n);
    printf("Stock updated.\n");
}
