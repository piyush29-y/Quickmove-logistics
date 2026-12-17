
#include <iostream>
#include <string>
#include <sstream>

#include "product.h"
#include "stock.h"

using namespace std;

int main()
{
    int choice = 0;
    string input;

    loadProducts();
    loadStock();

    cout << "Data Loaded Successfully!\n";

    cout << "\n==========================================\n";
    cout << "          QUICKMOVE LOGISTICS\n";
    cout << "==========================================\n";

    do
    {
        cout << "\n============== MAIN MENU ==============\n";

        cout << "1. Product Catalogue Management\n";
        cout << "2. Warehouse Stock Management\n";
        cout << "3. Goods Receipt Management\n";
        cout << "4. Order Management\n";
        cout << "5. Dispatch Management\n";
        cout << "6. Delivery Route Network\n";
        cout << "7. Reports\n";
        cout << "8. Dispatch History\n";
        cout << "9. Manage Staff\n";
        cout << "10. Logout\n";

        cout << "=======================================\n";
        cout << "Enter your choice: ";

        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> choice) || !(ss >> ws).eof())
        {
            cout << "Invalid input! Enter a number.\n";
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                productCatalogueMenu();
                break;

            case 2:
                stockManagementMenu();
                break;

            case 3:
                cout << "\nGoods Receipt Module - Coming Soon!\n";
                break;

            case 4:
                cout << "\nOrder Management Module - Coming Soon!\n";
                break;

            case 5:
                cout << "\nDispatch Management Module - Coming Soon!\n";
                break;

            case 6:
                cout << "\nDelivery Route Network - Coming Soon!\n";
                break;

            case 7:
                cout << "\nReports Module - Coming Soon!\n";
                break;

            case 8:
                cout << "\nDispatch History Module - Coming Soon!\n";
                break;

            case 9:
                cout << "\nStaff Management Module - Coming Soon!\n";
                break;

            case 10:
                cout << "\nThank you for using QuickMove Logistics!\n";
                cout << "Logged out successfully.\n";
                break;

            default:
                cout << "Invalid choice! Select 1 to 10.\n";
        }

    } while (choice != 10);

    return 0;
}
