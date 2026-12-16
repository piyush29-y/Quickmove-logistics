#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "goods_receipt.h"
#include "../common.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include <cstdio>
using namespace std;

static const string PRODUCT_FILE = "Data/products.txt";
static const string STOCK_FILE = "Data/stock.txt";
static const string RECEIPT_FILE = "Data/receipts.txt";

static void clearInputGR()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static bool productExists(const string &id)
{
    ifstream f(PRODUCT_FILE);
    string line;
    while (getline(f, line))
    {
        stringstream ss(line);
        string savedID;
        getline(ss, savedID, '|');
        if (savedID == id)
            return true;
    }
    return false;
}
static bool receiptExists(const string &id)
{
    ifstream f(RECEIPT_FILE);
    string line;
    while (getline(f, line))
    {
        stringstream ss(line);
        string savedID;
        getline(ss, savedID, '|');
        if (savedID == id)
            return true;
    }
    return false;
}
static vector<Stock> loadStock()
{
    vector<Stock> rows;
    ifstream f(STOCK_FILE);
    string line;
    while (getline(f, line))
    {
        stringstream ss(line);
        Stock s{};
        string qty;
        if (getline(ss, s.productID, '|') && getline(ss, s.binID, '|') && getline(ss, qty))
        {
            try
            {
                s.quantity = stoi(qty);
                rows.push_back(s);
            }
            catch (...)
            {
            }
        }
    }
    return rows;
}

static bool saveStock(const vector<Stock> &rows)
{
    const string temp = STOCK_FILE + ".tmp";

    ofstream f(temp);
    if (!f)
    {
        cout << "Cannot write stock file.\n";
        return false;
    }

    for (const Stock &s : rows)
    {
        f << s.productID << "|" << s.binID << "|" << s.quantity << "\n";
    }

    f.close();

    if (!f)
    {
        cout << "Failed to finish writing temporary stock file.\n";
        return false;
    }

    if (!MoveFileExA(
            temp.c_str(),
            STOCK_FILE.c_str(),
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        cout << "Could not safely replace stock file. Windows error: "
             << GetLastError() << "\n";
        return false;
    }

    return true;
}

void receiveGoods()
{
    Receipt r{};
    cout << "\n--- Receive Goods ---\nReceipt ID: ";
    cin >> r.receiptID;
    if (r.receiptID.empty() || receiptExists(r.receiptID))
    {
        cout << "Invalid or duplicate receipt ID.\n";
        return;
    }
    cout << "Product ID: ";
    cin >> r.productID;
    if (!productExists(r.productID))
    {
        cout << "Product not found. Ask Member 1 to add it first.\n";
        return;
    }
    cout << "Bin ID: ";
    cin >> r.binID;
    cout << "Quantity received: ";
    if (!(cin >> r.quantityReceived) || r.quantityReceived <= 0)
    {
        cout << "Quantity must be positive.\n";
        clearInputGR();
        return;
    }

    vector<Stock> rows = loadStock();
    bool matched = false;
    for (Stock &s : rows)
        if (s.productID == r.productID && s.binID == r.binID)
        {
            s.quantity += r.quantityReceived;
            matched = true;
            break;
        }
    if (!matched)
    {
        Stock s{};
        s.productID = r.productID;
        s.binID = r.binID;
        s.quantity = r.quantityReceived;
        rows.push_back(s);
    }
    if (!saveStock(rows))
        return;

    ofstream out(RECEIPT_FILE, ios::app);
    if (!out)
    {
        cout << "Stock updated, but receipt history file could not be opened. Contact team before retrying.\n";
        return;
    }
    out << r.receiptID << "|" << r.productID << "|" << r.quantityReceived << "|" << r.binID << "\n";
    if (!out)
    {
        cout << "Receipt history write failed. Check files before retrying.\n";
        return;
    }
    cout << "Goods received. Stock quantity has been increased.\n";
}
void viewReceiptResults()
{
    ifstream f(RECEIPT_FILE);
    cout << "\n--- Receipt Results ---\n";
    if (!f)
    {
        cout << "No receipt file found yet.\n";
        return;
    }
    cout << "Receipt ID | Product ID | Quantity | Bin ID\n";
    string line;
    bool any = false;
    while (getline(f, line))
    {
        stringstream ss(line);
        string a, b, c, d;
        if (getline(ss, a, '|') && getline(ss, b, '|') && getline(ss, c, '|') && getline(ss, d))
        {
            cout << a << " | " << b << " | " << c << " | " << d << "\n";
            any = true;
        }
    }
    if (!any)
        cout << "No receipt records.\n";
}
void goodsReceiptMenu()
{
    int ch;
    do
    {
        cout << "\n=== GOODS RECEIPT ===\n1. Receive Goods\n2. View Receipt Results\n0. Back\nChoice: ";
        if (!(cin >> ch))
        {
            cout << "Enter a number.\n";
            clearInputGR();
            ch = -1;
            continue;
        }
        switch (ch)
        {
        case 1:
            receiveGoods();
            break;
        case 2:
            viewReceiptResults();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}
