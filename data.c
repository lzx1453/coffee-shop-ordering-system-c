#include "data.h"
#include <stdlib.h>
#include <time.h>

// Global variables initialization
Customer customers[MAX_CUSTOMERS];
int customerCount = 0;
Drink drinks[MAX_DRINKS];
int drinkCount = 0;

// Load all data (customers, drinks, orders) from files
void loadData() {
    // Load customers
    FILE* f = fopen("customers.dat", "rb");
    if (f) {
        fread(&customerCount, sizeof(int), 1, f);
        fread(customers, sizeof(Customer), customerCount, f);
        fclose(f);
    }

    // Load drinks
    f = fopen("drinks.dat", "rb");
    if (f) {
        fread(&drinkCount, sizeof(int), 1, f);
        fread(drinks, sizeof(Drink), drinkCount, f);
        fclose(f);
    }
}

// Save customer data to file
void saveCustomers() {
    FILE* f = fopen("customers.dat", "wb");
    if (f) {
        fwrite(&customerCount, sizeof(int), 1, f);
        fwrite(customers, sizeof(Customer), customerCount, f);
        fclose(f);
    }
}

// Save drink data to file
void saveDrinks() {
    FILE* f = fopen("drinks.dat", "wb");
    if (f) {
        fwrite(&drinkCount, sizeof(int), 1, f);
        fwrite(drinks, sizeof(Drink), drinkCount, f);
        fclose(f);
    }
}

// Save a single order to file (append mode)
void saveOrder(Order order) {
    FILE* f = fopen("orders.dat", "ab");
    if (f) {
        fwrite(&order, sizeof(Order), 1, f);
        fclose(f);
    }
}

// Load all orders from file
Order* loadOrders(int* orderCount) {
    FILE* f = fopen("orders.dat", "rb");
    if (!f) {
        *orderCount = 0;
        return NULL;
    }

    // Calculate number of orders
    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);
    *orderCount = fileSize / sizeof(Order);
    rewind(f);

    // Allocate memory for orders
    Order* orders = malloc(*orderCount * sizeof(Order));
    if (orders) {
        fread(orders, sizeof(Order), *orderCount, f);
    }
    fclose(f);
    return orders;
}