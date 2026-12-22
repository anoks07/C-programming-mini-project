# Campus Bites: Restaurant Ordering and Billing System

## Problem
Small canteens take orders and make bills by hand, which causes wrong totals,
orders for sold-out items and no clear record of daily sales.

## Features
- Menu display, add item, update stock
- Order taking with stock control
- Automatic discount (5% from Rs 300, 10% from Rs 500) and 5% GST
- Cash, card or UPI payment (stored in a union)
- Daily sales report with best seller and low-stock list
- **Unique: smart substitute** suggests the closest-priced item in the same category when an item is sold out or short

## Compile and run
    gcc -std=c99 -Wall *.c -o restaurant
    ./restaurant          (Windows: restaurant.exe)

Dev-C++: File > New > Project > Console Application (C), add all .c files and common.h, set C99 (-std=c99), press F11.

## Modules
| File | Work | Member |
|---|---|---|
| menu.c | Menu and stock | Anotida Mutendera |
| order.c | Orders and substitute | Nishant Sharma |
| billing.c | Discount, tax, payment, bill | Anotida Mutendera |
| report.c | Records, report, union demo | Nishant Sharma |

common.h and main.c are shared.

## Algorithm
1. Load the menu from menu.dat (create defaults on first run).
2. Show the main menu.
3. For an order: get customer, pick items, check stock, suggest a substitute if needed.
4. Calculate subtotal, discount, GST and total.
5. Take payment, print the bill, save the sale and the new stock.
6. Repeat until the user chooses Exit.
