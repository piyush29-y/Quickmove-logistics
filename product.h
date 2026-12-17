
#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>

using namespace std;

// Product Node for Singly Linked List
struct ProductNode
{
    string productID;
    string productName;
    string category;
    int reorderLevel;
    ProductNode* next;
};

// Product Catalogue Functions
void productCatalogueMenu();

void addProduct();
void updateProduct();
void searchProduct();
void displayProducts();
void deleteProduct();

// Linked List Functions
void loadProducts();
void saveProducts();
ProductNode* findProduct(string id);

// Validation Functions
string inputProductID();
string inputProductName();
string inputCategory();
int inputReorderLevel();

bool isValidProductID(string id);
bool isValidText(string value);
bool isProductIDExists(string id);

#endif
