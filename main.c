#include "common.h"

float gstRate = 5.0f;
char restaurantName[] = "CAMPUS BITES";

void readText(const char *prompt, char *out, int size) {
    do {
        printf("%s", prompt);
        if (fgets(out, size, stdin) == NULL) exit(0);
        if (strchr(out, '\n') == NULL) {          /* discard extra input */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) ;
        }
        out[strcspn(out, "\n")] = '\0';
    } while (out[0] == '\0' || strchr(out, '|') != NULL);
}

int readInt(const char *prompt, int min, int max) {
    char line[32], extra;
    int value;
    while (1) {
        readText(prompt, line, sizeof line);
        if (sscanf(line, "%d %c", &value, &extra) == 1 && value >= min && value <= max)
            return value;
        printf("Invalid input. Try again.\n");
    }
}

float readFloat(const char *prompt, float min) {
    char line[32], extra;
    float value;
    while (1) {
        readText(prompt, line, sizeof line);
        if (sscanf(line, "%f %c", &value, &extra) == 1 && value >= min && value <= 100000)
            return value;
        printf("Invalid input. Try again.\n");
    }
}

void today(char *out) {
    time_t t = time(NULL);
    strftime(out, 11, "%Y-%m-%d", localtime(&t));
}

int main(void) {
    FoodItem menu[MAX_ITEMS];
    int n = 0;
    auto int choice;

    loadMenu(menu, &n);
    do {
        printf("\n===== %s =====\n", restaurantName);
        printf("1. Display Menu\n2. Place Order\n3. Add Food Item\n");
        printf("4. Update Stock\n5. Daily Sales Report\n6. Union Demo\n0. Exit\n");
        choice = readInt("Choice: ", 0, 6);

        switch (choice) {
        case 1: displayMenu(menu, n); break;
        case 2: {
            Order o;
            if (placeOrder(menu, n, &o)) {
                calculateBill(menu, n, &o);
                printf("\nAmount to pay: Rs %.2f\n", o.total);
                takePayment(&o);
                o.orderId = nextOrderId();
                printBill(menu, n, &o);
                saveSale(&o);
                saveMenu(menu, n);
            }
            break;
        }
        case 3: addItem(menu, &n); break;
        case 4: updateStock(menu, n); break;
        case 5: generateSalesReport(menu, n); break;
        case 6: unionDemo(); break;
        }
    } while (choice != 0);

    printf("Thank you!\n");
    return 0;
}
