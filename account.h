#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "data.h"

// Register a new customer
void registerCustomer();

// Deposit funds to customer account
void depositFunds(int customerIndex);

// View all registered customers (manager only)
void viewAllCustomers();

#endif