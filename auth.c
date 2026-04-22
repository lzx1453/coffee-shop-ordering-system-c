#include "auth.h"
#include <stdio.h>
#include <string.h>

// Manager password (can be modified in code or loaded from config)
#define MANAGER_PASSWORD "350234"

// Manager login logic
int managerLogin() {
    char password[MAX_NAME_LEN];
    printf("\nEnter manager password: ");
    scanf("%s", password);
    return strcmp(password, MANAGER_PASSWORD) == 0;
}

// Customer login logic (by account number)
int customerLogin() {
    char accountNum[MAX_ACCOUNT_LEN];
    printf("\nEnter your account number: ");
    scanf("%s", accountNum);

    // Search for customer by account number
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].accountNum, accountNum) == 0) {
            printf("Login successful! Welcome, %s!\n", customers[i].name);
            return i;  // Return customer index
        }
    }

    printf("Error: Account not found!\n");
    return -1;  // Login failed
}