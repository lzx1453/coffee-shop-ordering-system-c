#ifndef MENU_H
#define MENU_H

#include "data.h"

// Display main menu for users
void displayMainMenu();

// Display manager menu and handle choices
void displayManagerMenu();

// Display customer menu and handle choices
void displayCustomerMenu(int customerIndex);

// Display drink menu with prices
void displayDrinkMenu();


void addDrink();
void editDrinkPrice();


#endif