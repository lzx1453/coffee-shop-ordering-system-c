#ifndef AUTH_H
#define AUTH_H

#include "data.h"

// Manager login (returns 1 if success, 0 if failure)
int managerLogin();

// Customer login (returns index of customer if success, -1 if failure)
int customerLogin();

#endif