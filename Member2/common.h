#ifndef COMMON_H
#define COMMON_H
#include <string>
using namespace std;
struct Product { string productID, productName; int reorderLevel; };
struct Stock { string productID, binID; int quantity; };
struct Receipt { string receiptID, productID; int quantityReceived; string binID; };
struct Order { string orderID, customerID, productID; int quantity, priority; string status; };
#endif
