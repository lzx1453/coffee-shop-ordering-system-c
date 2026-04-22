#include "stats.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

// Generate sales report with total revenue and top-selling drinks
void generateSalesReport() {
    int orderCount;
    Order* orders = loadOrders(&orderCount);

    if (orderCount == 0) {
        printf("\nNo orders found. Sales report cannot be generated.\n");
        return;
    }

    // Calculate total revenue
    float totalRevenue = 0.0;
    for (int i = 0; i < orderCount; i++) {
        totalRevenue += orders[i].totalPrice;
    }

    // Count sales per drink
    typedef struct {
        char drinkName[MAX_NAME_LEN];
        int salesCount;
        float revenue;
    } DrinkSales;

    DrinkSales drinkSales[MAX_DRINKS] = {0};
    int salesCount = 0;

    for (int i = 0; i < orderCount; i++) {
        int found = 0;
        for (int j = 0; j < salesCount; j++) {
            if (strcmp(drinkSales[j].drinkName, orders[i].drinkName) == 0) {
                drinkSales[j].salesCount++;
                drinkSales[j].revenue += orders[i].totalPrice;
                found = 1;
                break;
            }
        }

        if (!found && salesCount < MAX_DRINKS) {
            strcpy(drinkSales[salesCount].drinkName, orders[i].drinkName);
            drinkSales[salesCount].salesCount = 1;
            drinkSales[salesCount].revenue = orders[i].totalPrice;
            salesCount++;
        }
    }

    // Sort by sales count (descending)
    for (int i = 0; i < salesCount - 1; i++) {
        for (int j = i + 1; j < salesCount; j++) {
            if (drinkSales[j].salesCount > drinkSales[i].salesCount) {
                DrinkSales temp = drinkSales[i];
                drinkSales[i] = drinkSales[j];
                drinkSales[j] = temp;
            }
        }
    }

    // Print report
    printf("\n===== Sales Report =====\n");
    printf("Total Orders: %d\n", orderCount);
    printf("Total Revenue: $%.2f\n", totalRevenue);
    printf("\nTop-Selling Drinks:\n");
    printf("Rank | Drink Name | Sales Count | Revenue\n");
    printf("------------------------------------------\n");
    for (int i = 0; i < salesCount; i++) {
        printf("%d    | %-10s | %11d | $%.2f\n", 
               i + 1, 
               drinkSales[i].drinkName, 
               drinkSales[i].salesCount, 
               drinkSales[i].revenue);
    }

    free(orders);  // Free allocated memory for orders
}