#include "order.h"
#include "menu.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

// Helper function to get current date and time
void getCurrentDateTime(char* date, int maxLen) {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    strftime(date, maxLen, "%Y-%m-%d %H:%M", tm_info);
}

// Place a new order with customizations
void placeOrder(int customerIndex) {
    displayDrinkMenu();
    int drinkChoice;
    printf("Enter drink number to order: ");
    scanf("%d", &drinkChoice);
    drinkChoice--;  // Convert to 0-based index

    if (drinkChoice < 0 || drinkChoice >= drinkCount) {
        printf("Error: Invalid drink number!\n");
        return;
    }

    Drink selectedDrink = drinks[drinkChoice];
    Order newOrder;
    strcpy(newOrder.accountNum, customers[customerIndex].accountNum);
    strcpy(newOrder.drinkName, selectedDrink.name);
    newOrder.totalPrice = selectedDrink.basePrice;
    newOrder.extraCount = 0;

    // Select bean type
    printf("\nSelect bean type (1-%d): ", selectedDrink.beanCount);
    int beanChoice;
    scanf("%d", &beanChoice);
    beanChoice--;
    strcpy(newOrder.bean, selectedDrink.beans[beanChoice].name);
    newOrder.totalPrice += selectedDrink.beans[beanChoice].price;

    // Select milk type
    printf("Select milk type (1-%d): ", selectedDrink.milkCount);
    int milkChoice;
    scanf("%d", &milkChoice);
    milkChoice--;
    strcpy(newOrder.milk, selectedDrink.milks[milkChoice].name);
    newOrder.totalPrice += selectedDrink.milks[milkChoice].price;

    // Select extra options
    printf("Add extra options? (1=Yes, 0=No): ");
    int addExtra;
    scanf("%d", &addExtra);
    while (addExtra && newOrder.extraCount < 3) {
        printf("Select extra (1-%d): ", selectedDrink.extraCount);
        int extraChoice;
        scanf("%d", &extraChoice);
        extraChoice--;
        strcpy(newOrder.extraNames[newOrder.extraCount], selectedDrink.extras[extraChoice].name);
        newOrder.totalPrice += selectedDrink.extras[extraChoice].price;
        newOrder.extraCount++;

        printf("Add another extra? (1=Yes, 0=No): ");
        scanf("%d", &addExtra);
    }

    // Check if balance is sufficient
    if (customers[customerIndex].balance < newOrder.totalPrice) {
        printf("Error: Insufficient balance! Your balance: $%.2f\n", customers[customerIndex].balance);
        return;
    }

    // Deduct balance and save order
    customers[customerIndex].balance -= newOrder.totalPrice;
    getCurrentDateTime(newOrder.date, MAX_DATE_LEN);
    customers[customerIndex].orders[customers[customerIndex].orderCount++] = newOrder;
    saveOrder(newOrder);
    saveCustomers();

    printf("\nOrder placed successfully! Total cost: $%.2f\n", newOrder.totalPrice);
    printf("Remaining balance: $%.2f\n", customers[customerIndex].balance);
}

// View all past orders for a customer
void viewOrderHistory(int customerIndex) {
    Customer customer = customers[customerIndex];
    printf("\n===== Order History for %s =====\n", customer.name);
    
    if (customer.orderCount == 0) {
        printf("No orders found.\n");
        return;
    }

    for (int i = 0; i < customer.orderCount; i++) {
        Order order = customer.orders[i];
        printf("\nOrder #%d - %s\n", i + 1, order.date);
        printf("Drink: %s\n", order.drinkName);
        printf("Customizations: %s bean, %s milk", order.bean, order.milk);
        
        for (int j = 0; j < order.extraCount; j++) {
            printf(", %s", order.extraNames[j]);
        }
        printf("\nTotal Price: $%.2f\n", order.totalPrice);
    }
}