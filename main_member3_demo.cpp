#include "Dispatch/dispatch.h"

#include <iostream>

int main() {
    DispatchManager dispatch;

    int choice;
    do {
        std::cout << "\n========== QUICKMOVE - MEMBER 3 DEMO ==========\n";
        std::cout << "1. Dispatch Management\n";
        std::cout << "2. Dispatch History\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1:
                dispatch.runMenu();
                break;
            case 2:
                dispatch.viewDispatchHistory();
                break;
            case 0:
                std::cout << "Exiting Member 3 demo.\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
