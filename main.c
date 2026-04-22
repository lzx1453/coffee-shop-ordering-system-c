#include "menu.h"
#include <stdio.h>

int main() {
    // Load data from files on startup
    loadData();

    // Initialize default drinks if none exist
    if (drinkCount == 0) {
        // Add default drink: Latte
        Drink latte;
        strcpy(latte.name, "Latte");
        latte.basePrice = 4.50;
        
        // Add bean options
        strcpy(latte.beans[0].name, "Arabica");
        latte.beans[0].price = 0.50;
        strcpy(latte.beans[1].name, "Robusta");
        latte.beans[1].price = 0.30;
        latte.beanCount = 2;
        
        // Add milk options
        strcpy(latte.milks[0].name, "Whole Milk");
        latte.milks[0].price = 0.00;
        strcpy(latte.milks[1].name, "Oat Milk");
        latte.milks[1].price = 0.80;
        strcpy(latte.milks[2].name, "Almond Milk");
        latte.milks[2].price = 0.70;
        latte.milkCount = 3;
        
        // Add extra options
        strcpy(latte.extras[0].name, "Extra Shot");
        latte.extras[0].price = 1.00;
        strcpy(latte.extras[1].name, "Sugar");
        latte.extras[1].price = 0.20;
        latte.extraCount = 2;
        
        drinks[drinkCount++] = latte;
        saveDrinks();
    }

    // Start main menu
    printf("Welcome to the Coffee Shop Ordering System!\n");
    displayMainMenu();

    return 0;
}