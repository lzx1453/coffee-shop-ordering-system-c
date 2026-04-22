#include <ctype.h>
#include "menu.h"
#include "auth.h"
#include "order.h"
#include "account.h"
#include "stats.h"
#include <stdio.h>
#include <stdlib.h>

// Implement the function to add a new drink  xiugai002
void addDrink() {
    if (drinkCount >= MAX_DRINKS) {
        printf("Error: Maximum number of drinks reached!\n");
        return;
    }

    Drink newDrink;
    char input[MAX_NAME_LEN];
    int c;

    // 清除输入缓冲区中残留的换行符（关键修复）
    while ((c = getchar()) != '\n' && c != EOF);

    printf("\n===== Add New Drink =====\n");
    printf("Enter drink name (enter 'q' to cancel): ");
    
    // 读取饮品名称（支持空格和q取消）
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Input error, operation cancelled.\n");
        return;
    }
    input[strcspn(input, "\n")] = '\0'; // 移除换行符

    if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
        printf("Operation cancelled.\n");
        return;
    }
    if (strlen(input) == 0) {
        printf("Drink name cannot be empty!\n");
        return;
    }
    strcpy(newDrink.name, input);

    // 读取基础价格（支持q取消）
    printf("Enter base price (enter 'q' to cancel): $");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Input error, operation cancelled.\n");
        return;
    }
    input[strcspn(input, "\n")] = '\0';

    if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
        printf("Operation cancelled.\n");
        return;
    }

    // 验证价格有效性
    char* endptr;
    newDrink.basePrice = strtof(input, &endptr);
    if (*endptr != '\0' || newDrink.basePrice <= 0) {
        printf("Invalid price! Please enter a positive number.\n");
        return;
    }

    // 初始化定制选项
    newDrink.beanCount = 0;
    newDrink.milkCount = 0;
    newDrink.extraCount = 0;

    drinks[drinkCount++] = newDrink;
    saveDrinks();
    printf("Drink added successfully!\n");
}


// Implement the function to edit a drink's base price
void editDrinkPrice() {
    // Check if there are no drinks in the menu
    if (drinkCount == 0) {
        printf("No drinks available to edit!\n");
        return;
    }

    // Display current menu for user selection
    displayDrinkMenu();
    int choice;
    printf("Enter the number of the drink to edit: ");
    scanf("%d", &choice);
    choice--; // Convert to 0-based index

    // Validate the selected drink number
    if (choice < 0 || choice >= drinkCount) {
        printf("Invalid drink number!\n");
        return;
    }

    // Update the base price and save changes
    printf("Enter new base price: $");
    scanf("%f", &drinks[choice].basePrice);
    saveDrinks();
    printf("Price updated successfully!\n");
}

// Main menu (entry point for all users)
void displayMainMenu() {
    int choice;
    while (1) {
        printf("\n===== Coffee Shop Ordering System =====\n");
        printf("1. Manager Login\n");
        printf("2. Customer Login\n");
        printf("3. Register New Customer\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (managerLogin()) {
                    displayManagerMenu();  // Jump to manager menu
                } else {
                    printf("Error: Invalid manager password!\n");
                }
                break;
            case 2: {
                int customerIndex = customerLogin();
                if (customerIndex != -1) {
                    displayCustomerMenu(customerIndex);  // Jump to customer menu
                }
                break;
            }
            case 3:
                registerCustomer();  // New customer registration
                break;
            case 4:
                printf("Thank you for using our system! Goodbye.\n");
                exit(0);  // Exit program
            default:
                printf("Error: Invalid choice! Please enter 1-4.\n");
        }
    }
}


// Manager menu (for administrative operations)   xiugai001
// Manager menu (for administrative operations)
void displayManagerMenu() {
    int choice;
    char input[50];
    while (1) {
        printf("\n===== Manager Menu =====\n");
        printf("1. Add New Drink\n");
        printf("2. Edit Drink Price\n");
        printf("3. View All Customers\n");
        printf("4. Generate Sales Report\n");
        printf("5. Logout\n");
        printf("Enter your choice (1-5): ");
        
        // 读取输入并清空缓冲区，避免残留字符影响下次输入
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            clearerr(stdin);  // 清除错误标志
            continue;
        }
        
        // 移除输入中的换行符
        input[strcspn(input, "\n")] = '\0';
        
        // 检查是否为空输入
        if (input[0] == '\0') {
            printf("Please try again.\n");
            continue;
        }
        
        // 检查是否为纯数字
        int isDigit = 1;
        for (int i = 0; input[i] != '\0'; i++) {
            if (!isdigit(input[i])) {
                isDigit = 0;
                break;
            }
        }
        if (!isDigit) {
            printf("Please try again.\n");
            continue;
        }
        
        // 转换为整数并检查范围
        choice = atoi(input);
        if (choice < 1 || choice > 5) {
            printf("Error: Invalid choice! Please enter 1-5.\n");
            continue;
        }
        
        // 处理有效选择
        switch (choice) {
            case 1:
                addDrink();
                break;
            case 2:
                editDrinkPrice();
                break;
            case 3:
                viewAllCustomers();
                break;
            case 4:
                generateSalesReport();
                break;
            case 5:
                printf("Logging out...\n");
                return;
        }
    }
}

// Customer menu (for regular users)
void displayCustomerMenu(int customerIndex) {
    int choice;
    while (1) {
        printf("\n===== Customer Menu =====\n");
        printf("1. View Drink Menu\n");
        printf("2. Place New Order\n");
        printf("3. View Order History\n");
        printf("4. Deposit Funds\n");
        printf("5. Logout\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayDrinkMenu();  // Show all available drinks
                break;
            case 2:
                placeOrder(customerIndex);  // Create new order
                break;
            case 3:
                viewOrderHistory(customerIndex);  // Show past orders
                break;
            case 4:
                depositFunds(customerIndex);  // Add money to account
                break;
            case 5:
                printf("Logging out...\n");
                return;  // Return to main menu
            default:
                printf("Error: Invalid choice! Please enter 1-5.\n");
        }
    }
}

// Display all drinks with base prices and customizations
void displayDrinkMenu() {
    printf("\n===== Drink Menu =====\n");
    for (int i = 0; i < drinkCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, drinks[i].name, drinks[i].basePrice);
        
        // Display bean options
        printf("   Bean Options: ");
        for (int j = 0; j < drinks[i].beanCount; j++) {
            printf("%s (+$%.2f), ", drinks[i].beans[j].name, drinks[i].beans[j].price);
        }
        printf("\b\b  \n");  // Remove trailing comma
        
        // Display milk options
        printf("   Milk Options: ");
        for (int j = 0; j < drinks[i].milkCount; j++) {
            printf("%s (+$%.2f), ", drinks[i].milks[j].name, drinks[i].milks[j].price);
        }
        printf("\b\b  \n");
        
        // Display extra options
        printf("   Extra Options: ");
        for (int j = 0; j < drinks[i].extraCount; j++) {
            printf("%s (+$%.2f), ", drinks[i].extras[j].name, drinks[i].extras[j].price);
        }
        printf("\b\b  \n\n");
    }
}

