#ifndef DATA_H
#define DATA_H

#include <stdio.h>
#include <string.h>

// Maximum limits
#define MAX_CUSTOMERS 100
#define MAX_DRINKS 20
#define MAX_ORDERS 500
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20
#define MAX_ACCOUNT_LEN 20
#define MAX_DATE_LEN 20

// Customization option structure (e.g., milk type, bean type)
typedef struct {
    char name[MAX_NAME_LEN];  // Option name (e.g., "Oat Milk")
    float price;              // Additional price for this option
} Option;

// Drink structure
typedef struct {
    char name[MAX_NAME_LEN];  // Drink name (e.g., "Latte")
    float basePrice;          // Base price without customizations
    Option beans[5];          // Coffee bean options (max 5)
    Option milks[5];          // Milk type options (max 5)
    Option extras[3];         // Extra options (e.g., "Extra Shot", "Sugar")
    int beanCount;            // Number of available bean options
    int milkCount;            // Number of available milk options
    int extraCount;           // Number of available extra options
} Drink;

// Order structure
typedef struct {
    char accountNum[MAX_ACCOUNT_LEN];  // Customer's account number
    char drinkName[MAX_NAME_LEN];      // Ordered drink name
    char bean[MAX_NAME_LEN];           // Selected bean type
    char milk[MAX_NAME_LEN];           // Selected milk type
    char extraNames[3][MAX_NAME_LEN];  // Selected extra options (e.g., "Extra Shot")
    int extraCount;                    // Number of selected extras
    float totalPrice;                  // Total order price
    char date[MAX_DATE_LEN];           // Order date (format: "YYYY-MM-DD HH:MM")
} Order;

// Customer structure
typedef struct {
    char accountNum[MAX_ACCOUNT_LEN];  // Unique account number (e.g., "CUST001")
    char name[MAX_NAME_LEN];           // Customer's full name
    char phone[MAX_PHONE_LEN];         // Customer's phone number
    float balance;                     // Account balance for payments
    Order orders[50];                  // Order history (max 50 orders)
    int orderCount;                    // Number of orders in history
} Customer;

// Global variables (extern for cross-file access)
extern Customer customers[MAX_CUSTOMERS];
extern int customerCount;
extern Drink drinks[MAX_DRINKS];
extern int drinkCount;

// File operation functions
void loadData();                  // Load all data from files on startup
void saveCustomers();             // Save customer data to "customers.dat"
void saveDrinks();                // Save drink data to "drinks.dat"
void saveOrder(Order order);      // Save a single order to "orders.dat"
Order* loadOrders(int* orderCount); // Load all orders from "orders.dat"

#endif