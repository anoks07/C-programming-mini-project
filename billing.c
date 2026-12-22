/* Module 3: Discount, tax, payment and bill */
#include "common.h"

float getDiscount(float subtotal) {
    if (subtotal >= 500) return subtotal * 0.10f;
    if (subtotal >= 300) return subtotal * 0.05f;
    return 0;
}

void calculateBill(const FoodItem *menu, int n, Order *o) {
    register int i, j;
    auto float sum = 0;
    for (i = 0; i < o->count; i++)
        for (j = 0; j < n; j++)
            if (menu[j].id == o->itemId[i])
                sum += menu[j].price * o->qty[i];
    o->subtotal = sum;
    o->discount = getDiscount(sum);
    o->tax = (sum - o->discount) * gstRate / 100;
    o->total = sum - o->discount + o->tax;
}

void takePayment(Order *o) {
    o->payType = (PayType)readInt("Pay by 1.Cash 2.Card 3.UPI: ", 1, 3);
    switch (o->payType) {
    case PAY_CASH:
        o->pay.cashGiven = readFloat("Cash given: ", o->total);
        break;
    case PAY_CARD:
        o->pay.cardLast4 = readInt("Last 4 digits of card: ", 0, 9999);
        break;
    case PAY_UPI:
        readText("UPI reference: ", o->pay.upiRef, sizeof o->pay.upiRef);
        break;
    }
}

void printBill(const FoodItem *menu, int n, const Order *o) {
    register int i, j;
    char date[11];
    today(date);
    printf("\n---------- %s ----------\n", restaurantName);
    printf("Order #%d   Date: %s\n", o->orderId, date);
    printf("Customer: %s (%s)\n", o->customer.name, o->customer.phone);
    for (i = 0; i < o->count; i++)
        for (j = 0; j < n; j++)
            if (menu[j].id == o->itemId[i])
                printf("%-18s x%-3d %9.2f\n", menu[j].name, o->qty[i], menu[j].price * o->qty[i]);
    printf("Subtotal: %.2f\nDiscount: %.2f\nGST (%.0f%%): %.2f\nTOTAL: Rs %.2f\n",
           o->subtotal, o->discount, gstRate, o->tax, o->total);
    if (o->payType == PAY_CASH)
        printf("Cash: %.2f  Change: %.2f\n", o->pay.cashGiven, o->pay.cashGiven - o->total);
    else if (o->payType == PAY_CARD)
        printf("Paid by card ending %04d\n", o->pay.cardLast4);
    else
        printf("Paid by UPI, ref %s\n", o->pay.upiRef);
}
