#include "account.h"
#include <stdio.h>
#include <string.h>

// Generate unique account number (e.g., CUST001, CUST002)
void generateAccountNumber(char* accountNum) {
    sprintf(accountNum, "CUST%03d", customerCount + 1);
}

// Register a new customer with basic info
void registerCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached!\n");
        return;
    }

    Customer newCustomer;
    generateAccountNumber(newCustomer.accountNum);
    newCustomer.balance = 0.0;
    newCustomer.orderCount = 0;

    printf("\n===== New Customer Registration =====\n");
    printf("Account Number: %s (auto-generated)\n", newCustomer.accountNum);
    printf("Enter your full name: ");
    scanf(" %[^\n]s", newCustomer.name);  // Allow spaces in name
    printf("Enter your phone number: ");
    scanf("%s", newCustomer.phone);

    // Add to customer list and save
    customers[customerCount++] = newCustomer;
    saveCustomers();

    printf("\nRegistration successful! Your account number: %s\n", newCustomer.accountNum);
    printf("Please deposit funds to place orders.\n");
}

// Deposit funds to customer account
void depositFunds(int customerIndex) {
    float amount;
    printf("\nEnter deposit amount: $");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Error: Amount must be positive!\n");
        return;
    }

    customers[customerIndex].balance += amount;
    saveCustomers();
    printf("Deposit successful! New balance: $%.2f\n", customers[customerIndex].balance);
}

// View all customers (manager function)
void viewAllCustomers() {
    printf("\n===== All Registered Customers =====\n");
    printf("Total customers: %d\n", customerCount);
    
    for (int i = 0; i < customerCount; i++) {
        Customer customer = customers[i];
        printf("\nCustomer #%d\n", i + 1);
        printf("Account Number: %s\n", customer.accountNum);
        printf("Name: %s\n", customer.name);
        printf("Phone: %s\n", customer.phone);
        printf("Balance: $%.2f\n", customer.balance);
        printf("Order Count: %d\n", customer.orderCount);
    }
}