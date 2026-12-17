
#ifndef STOCK_H
#define STOCK_H

#include <iostream>
#include <string>
using namespace std;

struct StockNode
{
    string productID;
    int currentStock;
    string binID;
    StockNode* next;
};

void stockManagementMenu();

void addStock();
void updateStock();
void viewAllStock();
void searchStockByProductID();
void searchStockByBinID();
void stockAvailabilityCheck();
void lowStockAlert();

void loadStock();
void saveStock();

StockNode* findStock(string productID);

#endif
