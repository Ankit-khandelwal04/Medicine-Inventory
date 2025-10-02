#include <iostream>
#include <limits>
#include "Inventory.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void displayMenu() {
    std::cout << "\n===== Medicine Inventory Manager =====\n\n"
              << "1. Add Medicine\n"
              << "2. View Earliest Expiry Medicine\n"
              << "3. Remove Expired Medicines\n"
              << "4. Search Medicine\n"
              << "5. Update Medicine Stock\n"
              << "6. Display All Medicines\n"
              << "7. Save and Exit\n"
              << "======================================\n"
              << "Enter your choice (1-7): ";
}

void addMedicineUI(Inventory& inventory) {
    std::string name, batchNo, expiryDate;
    int quantity;

    std::cout << "\nEnter Medicine Details:\n";
    std::cout << "Name: ";
    std::cin.ignore();
    std::getline(std::cin, name);
    
    std::cout << "Batch No: ";
    std::getline(std::cin, batchNo);
    
    std::cout << "Expiry Date (YYYY-MM-DD): ";
    std::getline(std::cin, expiryDate);
    
    std::cout << "Quantity: ";
    std::cin >> quantity;

    Medicine medicine(name, batchNo, expiryDate, quantity);
    if (inventory.addMedicine(medicine)) {
        std::cout << "Medicine added successfully!\n";
    }
}

void searchMedicineUI(Inventory& inventory) {
    std::string searchKey;
    std::cout << "\nEnter medicine name or batch number to search: ";
    std::cin.ignore();
    std::getline(std::cin, searchKey);
    inventory.searchMedicine(searchKey);
}

void updateStockUI(Inventory& inventory) {
    std::string batchNo;
    int newQuantity;

    std::cout << "\nEnter batch number: ";
    std::cin.ignore();
    std::getline(std::cin, batchNo);
    
    std::cout << "Enter new quantity: ";
    std::cin >> newQuantity;

    if (inventory.updateStock(batchNo, newQuantity)) {
        std::cout << "Stock updated successfully!\n";
    }
}

int main() {
    Inventory inventory;
    int choice;

    while (true) {
        displayMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 7.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addMedicineUI(inventory);
                break;
            case 2:
                inventory.viewEarliestExpiry();
                break;
            case 3:
                inventory.removeExpiredMedicines();
                break;
            case 4:
                searchMedicineUI(inventory);
                break;
            case 5:
                updateStockUI(inventory);
                break;
            case 6:
                inventory.displayAll();
                break;
            case 7:
                inventory.saveAndExit();
                return 0;
            default:
                std::cout << "Invalid choice. Please enter a number between 1 and 7.\n";
        }
    }

    return 0;
}