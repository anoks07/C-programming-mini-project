#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 50
#define MAX_CART  20
#define MENU_FILE  "menu.dat"
#define SALES_FILE "sales.txt"
#define SOLD_FILE  "sold.txt"

typedef struct {
    int id;
    char name[30];
    char category[15];
    float price;
    int stock;
} FoodItem;

typedef struct {
    char name[30];
    char phone[15];
} Customer;

/* Union: all members share the same memory */
typedef union {
    float cashGiven;
    int cardLast4;
    char upiRef[20];
} PaymentInfo;

/* Tag that tells which union member is active */
typedef enum { PAY_CASH = 1, PAY_CARD, PAY_UPI } PayType;

typedef struct {
    int orderId;
    Customer customer;
    int itemId[MAX_CART];
    int qty[MAX_CART];
    int count;
    float subtotal, discount, tax, total;
    PayType payType;
    PaymentInfo pay;
} Order;

/* extern: defined in main.c, used in other files */
extern float gstRate;
extern char restaurantName[];

/* Input helpers (main.c) */
void readText(const char *prompt, char *out, int size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min);
void today(char *out);

/* Module 1: menu.c */
void loadMenu(FoodItem *menu, int *n);
void saveMenu(const FoodItem *menu, int n);
void displayMenu(const FoodItem *menu, int n);
void addItem(FoodItem *menu, int *n);
void updateStock(FoodItem *menu, int n);
FoodItem *findItem(FoodItem *menu, int n, int id);

/* Module 2: order.c */
void getCustomer(Customer *c);
void suggestSubstitute(const FoodItem *menu, int n, const FoodItem *wanted);
void addToCart(Order *o, FoodItem *item, int qty);
int placeOrder(FoodItem *menu, int n, Order *o);

/* Module 3: billing.c */
float getDiscount(float subtotal);
void calculateBill(const FoodItem *menu, int n, Order *o);
void takePayment(Order *o);
void printBill(const FoodItem *menu, int n, const Order *o);

/* Module 4: report.c */
int nextOrderId(void);
void saveSale(const Order *o);
void generateSalesReport(const FoodItem *menu, int n);
void unionDemo(void);

#endif
