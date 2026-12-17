
#include "stock.h"
#include "product.h"

#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>

using namespace std;

const string STOCK_FILE = "stock.txt";

StockNode* stockHead = NULL;

// Remove extra spaces
string stockTrim(string value)
{
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos)
        return "";

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Convert text to uppercase
string stockUpper(string value)
{
    for (int i = 0; i < (int)value.length(); i++)
        value[i] = toupper((unsigned char)value[i]);

    return value;
}

// Validate Product ID
bool validStockProductID(string id)
{
    if (id.empty() || id.length() > 15)
        return false;

    for (int i = 0; i < (int)id.length(); i++)
    {
        if (!isalnum((unsigned char)id[i]))
            return false;
    }

    return true;
}

// Validate Bin ID
bool validBinID(string id)
{
    if (id.empty() || id.length() > 20)
        return false;

    for (int i = 0; i < (int)id.length(); i++)
    {
        if (!isalnum((unsigned char)id[i]) && id[i] != '-')
            return false;
    }

    return true;
}

// Find stock using Product ID
StockNode* findStock(string productID)
{
    StockNode* temp = stockHead;

    while (temp != NULL)
    {
        if (stockUpper(temp->productID) == stockUpper(productID))
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// Input Product ID
string inputStockProductID()
{
    string id;

    while (true)
    {
        cout << "Enter Product ID: ";
        getline(cin, id);

        id = stockUpper(stockTrim(id));

        if (!validStockProductID(id))
        {
            cout << "Invalid Product ID! Use letters and numbers only.\n";
            continue;
        }

        if (findProduct(id) == NULL)
        {
            cout << "Product ID not found in Product Catalogue!\n";
            continue;
        }

        return id;
    }
}

// Input quantity
int inputStockQuantity(bool allowZero)
{
    string value;
    int quantity;

    while (true)
    {
        cout << "Enter Quantity: ";
        getline(cin, value);

        stringstream ss(value);

        if (!(ss >> quantity) || !(ss >> ws).eof())
        {
            cout << "Invalid input! Enter a whole number.\n";
            continue;
        }

        if (quantity < 0 || (!allowZero && quantity == 0))
        {
            if (allowZero)
                cout << "Quantity cannot be negative!\n";
            else
                cout << "Quantity must be greater than zero!\n";

            continue;
        }

        return quantity;
    }
}

// Input Bin ID
string inputStockBinID()
{
    string bin;

    while (true)
    {
        cout << "Enter Bin ID: ";
        getline(cin, bin);

        bin = stockUpper(stockTrim(bin));

        if (!validBinID(bin))
        {
            cout << "Invalid Bin ID! Use letters, numbers and hyphen only.\n";
            continue;
        }

        return bin;
    }
}

// Save stock records
void saveStock()
{
    ofstream file(STOCK_FILE.c_str());

    if (!file)
    {
        cout << "Error: Unable to save stock data!\n";
        return;
    }

    StockNode* temp = stockHead;

    while (temp != NULL)
    {
        file << temp->productID << "|"
             << temp->currentStock << "|"
             << temp->binID << "\n";

        temp = temp->next;
    }

    file.close();
}

// Load stock records
void loadStock()
{
    ifstream file(STOCK_FILE.c_str());

    if (!file)
        return;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, quantityText, bin, extra;
        int quantity;

        if (!getline(ss, id, '|') ||
            !getline(ss, quantityText, '|') ||
            !getline(ss, bin))
            continue;

        if (getline(ss, extra, '|'))
            continue;

        id = stockUpper(stockTrim(id));
        bin = stockUpper(stockTrim(bin));

        stringstream numberStream(quantityText);

        if (!(numberStream >> quantity) ||
            !(numberStream >> ws).eof())
            continue;

        // Ignore invalid or duplicate records
        if (!validStockProductID(id) ||
            !validBinID(bin) ||
            quantity < 0 ||
            findProduct(id) == NULL ||
            findStock(id) != NULL)
            continue;

        StockNode* newNode = new StockNode;

        newNode->productID = id;
        newNode->currentStock = quantity;
        newNode->binID = bin;
        newNode->next = NULL;

        if (stockHead == NULL)
        {
            stockHead = newNode;
        }
        else
        {
            StockNode* temp = stockHead;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }
    }

    file.close();
}

// 1. Add Stock
void addStock()
{
    cout << "\n========== ADD STOCK ==========\n";

    string id = inputStockProductID();

    if (findStock(id) != NULL)
    {
        cout << "Stock record already exists for this Product ID!\n";
        cout << "Use Update Stock to change its quantity.\n";
        return;
    }

    int quantity = inputStockQuantity(true);
    string bin = inputStockBinID();

    StockNode* newNode = new StockNode;

    newNode->productID = id;
    newNode->currentStock = quantity;
    newNode->binID = bin;
    newNode->next = NULL;

    if (stockHead == NULL)
    {
        stockHead = newNode;
    }
    else
    {
        StockNode* temp = stockHead;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    saveStock();

    cout << "\nStock added successfully!\n";
    cout << "Product ID: " << id << endl;
    cout << "Quantity: " << quantity << endl;
    cout << "Bin ID: " << bin << endl;
}

// 2. Update Stock
void updateStock()
{
    cout << "\n========== UPDATE STOCK ==========\n";

    string id = inputStockProductID();

    StockNode* temp = findStock(id);

    if (temp == NULL)
    {
        cout << "Stock record not found!\n";
        return;
    }

    cout << "\nCurrent Stock: " << temp->currentStock << endl;
    cout << "Current Bin ID: " << temp->binID << endl;

    cout << "\nEnter new stock details:\n";

    int quantity = inputStockQuantity(true);
    string bin = inputStockBinID();

    temp->currentStock = quantity;
    temp->binID = bin;

    saveStock();

    cout << "\nStock updated successfully!\n";
}

// 3. View All Stock
void viewAllStock()
{
    cout << "\n========== ALL WAREHOUSE STOCK ==========\n";

    if (stockHead == NULL)
    {
        cout << "No stock records available!\n";
        return;
    }

    StockNode* temp = stockHead;

    while (temp != NULL)
    {
        ProductNode* product = findProduct(temp->productID);

        cout << "\nProduct ID: " << temp->productID << endl;

        if (product != NULL)
            cout << "Product Name: " << product->productName << endl;

        cout << "Current Stock: " << temp->currentStock << endl;
        cout << "Bin ID: " << temp->binID << endl;

        temp = temp->next;
        cout << "-----------------------------\n";
    }
}

// 4. Search Stock by Product ID
void searchStockByProductID()
{
    cout << "\n========== SEARCH BY PRODUCT ID ==========\n";

    string id = inputStockProductID();

    StockNode* temp = findStock(id);

    if (temp == NULL)
    {
        cout << "No stock record found for this Product ID!\n";
        return;
    }

    ProductNode* product = findProduct(id);

    cout << "\nStock Record Found!\n";
    cout << "Product ID: " << temp->productID << endl;

    if (product != NULL)
        cout << "Product Name: " << product->productName << endl;

    cout << "Current Stock: " << temp->currentStock << endl;
    cout << "Bin ID: " << temp->binID << endl;
}

// 5. Search Stock by Bin ID
void searchStockByBinID()
{
    cout << "\n========== SEARCH BY BIN ID ==========\n";

    string bin = inputStockBinID();

    StockNode* temp = stockHead;
    bool found = false;

    while (temp != NULL)
    {
        if (stockUpper(temp->binID) == bin)
        {
            ProductNode* product = findProduct(temp->productID);

            cout << "\nStock Record Found!\n";
            cout << "Product ID: " << temp->productID << endl;

            if (product != NULL)
                cout << "Product Name: " << product->productName << endl;

            cout << "Current Stock: " << temp->currentStock << endl;
            cout << "Bin ID: " << temp->binID << endl;

            found = true;
        }

        temp = temp->next;
    }

    if (!found)
        cout << "No stock found in this Bin ID!\n";
}

// 6. Stock Availability Check
void stockAvailabilityCheck()
{
    cout << "\n========== STOCK AVAILABILITY CHECK ==========\n";

    string id = inputStockProductID();

    StockNode* temp = findStock(id);

    if (temp == NULL)
    {
        cout << "No stock record found for this product!\n";
        return;
    }

    cout << "Available Stock: " << temp->currentStock << endl;

    int requiredQuantity;

    while (true)
    {
        cout << "Enter Required Quantity: ";

        string value;
        getline(cin, value);

        stringstream ss(value);

        if (!(ss >> requiredQuantity) || !(ss >> ws).eof())
        {
            cout << "Invalid input! Enter a whole number.\n";
            continue;
        }

        if (requiredQuantity <= 0)
        {
            cout << "Required quantity must be greater than zero!\n";
            continue;
        }

        break;
    }

    if (temp->currentStock >= requiredQuantity)
    {
        cout << "\nStock Available!\n";
        cout << "Remaining Stock After Requirement: "
             << temp->currentStock - requiredQuantity << endl;
    }
    else
    {
        cout << "\nInsufficient Stock!\n";
        cout << "Shortage: "
             << requiredQuantity - temp->currentStock << endl;
    }
}

// 7. Low Stock Alert
void lowStockAlert()
{
    cout << "\n========== LOW STOCK ALERT ==========\n";

    if (stockHead == NULL)
    {
        cout << "No stock records available!\n";
        return;
    }

    StockNode* temp = stockHead;
    bool found = false;

    while (temp != NULL)
    {
        ProductNode* product = findProduct(temp->productID);

        if (product != NULL &&
            temp->currentStock <= product->reorderLevel)
        {
            cout << "\nLOW STOCK WARNING!\n";
            cout << "Product ID: " << temp->productID << endl;
            cout << "Product Name: " << product->productName << endl;
            cout << "Current Stock: " << temp->currentStock << endl;
            cout << "Reorder Level: " << product->reorderLevel << endl;
            cout << "Bin ID: " << temp->binID << endl;

            found = true;
        }

        temp = temp->next;
    }

    if (!found)
        cout << "No low stock products. All stock levels are sufficient.\n";
}

// Warehouse Stock Management Menu
void stockManagementMenu()
{
    int choice;

    do
    {
        cout << "\n========== WAREHOUSE STOCK MANAGEMENT ==========\n";
        cout << "1. Add Stock\n";
        cout << "2. Update Stock\n";
        cout << "3. View All Stock\n";
        cout << "4. Search Stock by Product ID\n";
        cout << "5. Search Stock by Bin ID\n";
        cout << "6. Stock Availability Check\n";
        cout << "7. Low Stock Alert\n";
        cout << "8. Back to Main Menu\n";

        cout << "\nEnter your choice: ";

        string input;
        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> choice) || !(ss >> ws).eof())
        {
            cout << "Invalid input! Enter a number from 1 to 8.\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                addStock();
                break;

            case 2:
                updateStock();
                break;

            case 3:
                viewAllStock();
                break;

            case 4:
                searchStockByProductID();
                break;

            case 5:
                searchStockByBinID();
                break;

            case 6:
                stockAvailabilityCheck();
                break;

            case 7:
                lowStockAlert();
                break;

            case 8:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Select 1 to 8.\n";
        }

    } while (choice != 8);
}
