
#include "product.h"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <cctype>

using namespace std;

const string FILE_NAME = "product.txt";

ProductNode* head = NULL;

// Convert string to uppercase
string toUpperCase(string value)
{
    for (int i = 0; i < value.length(); i++)
    {
        value[i] = toupper((unsigned char)value[i]);
    }

    return value;
}

// Remove leading and trailing spaces
string trim(string value)
{
    size_t first = value.find_first_not_of(" \t");

    if (first == string::npos)
        return "";

    size_t last = value.find_last_not_of(" \t");

    return value.substr(first, last - first + 1);
}

// Validate Product ID
bool isValidProductID(string id)
{
    if (id.empty())
        return false;

    for (int i = 0; i < id.length(); i++)
    {
        if (!isalnum((unsigned char)id[i]))
            return false;
    }

    return true;
}

// Validate Product Name and Category
bool isValidText(string value)
{
    if (value.empty() || value.length() > 50)
        return false;

    bool hasLetter = false;

    for (int i = 0; i < value.length(); i++)
    {
        char ch = value[i];

        if (isalpha((unsigned char)ch))
            hasLetter = true;

        if (!isalnum((unsigned char)ch) &&
            ch != ' ' && ch != '-' && ch != '&')
        {
            return false;
        }
    }

    return hasLetter;
}

// Check duplicate Product ID
bool isProductIDExists(string id)
{
    ProductNode* temp = head;

    while (temp != NULL)
    {
        if (temp->productID == toUpperCase(id))
            return true;

        temp = temp->next;
    }

    return false;
}

// Search node using Product ID
ProductNode* findProduct(string id)
{
    ProductNode* temp = head;

    id = toUpperCase(trim(id));

    while (temp != NULL)
    {
        if (temp->productID == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// Input Product ID
string inputProductID()
{
    string id;

    while (true)
    {
        cout << "Enter Product ID: ";
        getline(cin, id);

        id = toUpperCase(trim(id));

        if (!isValidProductID(id))
        {
            cout << "Invalid ID! Use letters and numbers only.\n";
            continue;
        }

        if (isProductIDExists(id))
        {
            cout << "Product ID already exists!\n";
            continue;
        }

        return id;
    }
}

// Input Product Name
string inputProductName()
{
    string name;

    while (true)
    {
        cout << "Enter Product Name: ";
        getline(cin, name);

        name = trim(name);

        if (!isValidText(name))
        {
            cout << "Invalid name! Enter valid text.\n";
            continue;
        }

        return name;
    }
}

// Input Category
string inputCategory()
{
    string category;

    while (true)
    {
        cout << "Enter Category: ";
        getline(cin, category);

        category = trim(category);

        if (!isValidText(category))
        {
            cout << "Invalid category! Enter valid text.\n";
            continue;
        }

        return category;
    }
}

// Save linked list to file
// Format: ProductID|ProductName|Category|ReorderLevel
void saveProducts()
{
    ofstream file(FILE_NAME.c_str());

    if (!file)
    {
        cout << "Error opening product file!\n";
        return;
    }

    ProductNode* temp = head;

    while (temp != NULL)
    {
        file << temp->productID << "|"
             << temp->productName << "|"
             << temp->category << "|"
             << temp->reorderLevel << "\n";

        temp = temp->next;
    }

    file.close();
}

// Load products from file
void loadProducts()
{
    ifstream file(FILE_NAME.c_str());

    if (!file)
        return;

    // Clear existing linked list
    ProductNode* temp = head;

    while (temp != NULL)
    {
        ProductNode* nextNode = temp->next;
        delete temp;
        temp = nextNode;
    }

    head = NULL;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, name, category, reorderText, extra;
        int reorderLevel = 0;

        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, category, '|'))
        {
            continue;
        }

        // Accept older three-field records; their reorder level defaults to 0.
        if (getline(ss, reorderText, '|'))
        {
            stringstream numberStream(reorderText);
            if (!(numberStream >> reorderLevel) ||
                !(numberStream >> ws).eof() || reorderLevel < 0 ||
                getline(ss, extra, '|'))
            {
                continue;
            }
        }

        id = toUpperCase(trim(id));
        name = trim(name);
        category = trim(category);

        if (!isValidProductID(id) ||
            !isValidText(name) ||
            !isValidText(category) ||
            isProductIDExists(id))
        {
            continue;
        }

        ProductNode* newNode = new ProductNode;

        newNode->productID = id;
        newNode->productName = name;
        newNode->category = category;
        newNode->reorderLevel = reorderLevel;
        newNode->next = NULL;

        // Insert at end
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            ProductNode* last = head;

            while (last->next != NULL)
                last = last->next;

            last->next = newNode;
        }
    }

    file.close();
}

// Input Reorder Level (zero or a positive whole number)
int inputReorderLevel()
{
    string value;
    int reorderLevel;

    while (true)
    {
        cout << "Enter Reorder Level: ";
        getline(cin, value);

        stringstream ss(value);
        if (!(ss >> reorderLevel) || !(ss >> ws).eof() || reorderLevel < 0)
        {
            cout << "Invalid reorder level! Enter zero or a positive whole number.\n";
            continue;
        }

        return reorderLevel;
    }
}

// Display one product
void showProduct(ProductNode* p)
{
    cout << left
         << setw(15) << p->productID
         << setw(22) << p->productName
         << setw(20) << p->category
         << setw(16) << p->reorderLevel
         << "\n";
}

// Add Product
void addProduct()
{
    cout << "\n===== ADD NEW PRODUCT =====\n";

    string id = inputProductID();
    string name = inputProductName();
    string category = inputCategory();
    int reorderLevel = inputReorderLevel();

    ProductNode* newNode = new ProductNode;

    newNode->productID = id;
    newNode->productName = name;
    newNode->category = category;
    newNode->reorderLevel = reorderLevel;
    newNode->next = NULL;

    // Insert at end of linked list
    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        ProductNode* temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    saveProducts();

    cout << "\nProduct added successfully!\n";
}

// Update Product
void updateProduct()
{
    cout << "\n===== UPDATE PRODUCT =====\n";

    string id;

    cout << "Enter Product ID to update: ";
    getline(cin, id);

    ProductNode* p = findProduct(id);

    if (p == NULL)
    {
        cout << "Product not found!\n";
        return;
    }

    cout << "\nExisting Product Details:\n";
    showProduct(p);

    cout << "\nEnter New Details:\n";

    p->productName = inputProductName();
    p->category = inputCategory();
    p->reorderLevel = inputReorderLevel();

    saveProducts();

    cout << "\nProduct updated successfully!\n";
}

// Search Product by ID or Name
void searchProduct()
{
    cout << "\n===== SEARCH PRODUCT =====\n";

    string key;

    cout << "Enter Product ID or Name: ";
    getline(cin, key);

    key = trim(key);

    if (key.empty())
    {
        cout << "Search value cannot be empty!\n";
        return;
    }

    ProductNode* temp = head;
    bool found = false;

    while (temp != NULL)
    {
        string id = toUpperCase(temp->productID);
        string name = toUpperCase(temp->productName);
        string search = toUpperCase(key);

        if (id == search || name.find(search) != string::npos)
        {
            if (!found)
            {
                cout << "\n"
                     << left
                     << setw(15) << "Product ID"
                     << setw(22) << "Product Name"
                     << setw(20) << "Category"
                     << setw(16) << "Reorder Level"
                     << "\n";

                cout << string(73, '-') << "\n";
            }

            showProduct(temp);
            found = true;
        }

        temp = temp->next;
    }

    if (!found)
        cout << "Product not found!\n";
}

// Display All Products
void displayProducts()
{
    cout << "\n===== ALL PRODUCTS =====\n";

    if (head == NULL)
    {
        cout << "No products available!\n";
        return;
    }

    cout << left
         << setw(15) << "Product ID"
         << setw(22) << "Product Name"
         << setw(20) << "Category"
         << setw(16) << "Reorder Level"
         << "\n";

    cout << string(73, '-') << "\n";

    ProductNode* temp = head;

    while (temp != NULL)
    {
        showProduct(temp);
        temp = temp->next;
    }
}

// Delete Product
void deleteProduct()
{
    cout << "\n===== DELETE PRODUCT =====\n";

    string id;

    cout << "Enter Product ID to delete: ";
    getline(cin, id);

    id = toUpperCase(trim(id));

    if (!isValidProductID(id))
    {
        cout << "Invalid Product ID!\n";
        return;
    }

    ProductNode* temp = head;
    ProductNode* previous = NULL;

    while (temp != NULL && temp->productID != id)
    {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Product not found!\n";
        return;
    }

    cout << "Are you sure you want to delete "
         << temp->productName << "? (Y/N): ";

    string answer;
    getline(cin, answer);

    if (answer.length() != 1)
    {
        cout << "Invalid confirmation!\n";
        return;
    }

    char confirm = toupper((unsigned char)answer[0]);

    if (confirm != 'Y' && confirm != 'N')
    {
        cout << "Enter Y or N only!\n";
        return;
    }

    if (confirm == 'N')
    {
        cout << "Deletion cancelled.\n";
        return;
    }

    if (previous == NULL)
        head = temp->next;
    else
        previous->next = temp->next;

    delete temp;

    saveProducts();

    cout << "Product deleted successfully!\n";
}

// Product Catalogue Menu
void productCatalogueMenu()
{
    loadProducts();

    int choice = 0;
    string input;

    do
    {
        cout << "\n====================================\n";
        cout << "      PRODUCT CATALOGUE MANAGEMENT\n";
        cout << "====================================\n";

        cout << "1. Add New Product\n";
        cout << "2. Update Product Details\n";
        cout << "3. Search Product\n";
        cout << "4. Display All Products\n";
        cout << "5. Delete Product\n";
        cout << "6. Back to Main Menu\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> choice) || !(ss >> ws).eof())
        {
            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                updateProduct();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                displayProducts();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice! Select 1 to 6.\n";
        }

    } while (choice != 6);
}
