#include "Inventory.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

Inventory::Inventory() {
    loadFromFile();
}

Inventory::~Inventory() {
    saveToFile();
}

void Inventory::loadFromFile() {
    std::ifstream file(dataFile);
    if (!file) return;

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string name, batchNo, expiryDate, quantityStr;
        
        std::getline(ss, name, ',');
        std::getline(ss, batchNo, ',');
        std::getline(ss, expiryDate, ',');
        std::getline(ss, quantityStr, ',');
        
        int quantity = std::stoi(quantityStr);
        Medicine med(name, batchNo, expiryDate, quantity);
        
        medicineMap[batchNo] = med;
        medicineHeap.push(med);
    }
    file.close();
}

void Inventory::saveToFile() const {
    std::ofstream file(dataFile);
    if (!file) {
        std::cerr << "Error: Could not open file for saving.\n";
        return;
    }

    auto tempHeap = medicineHeap;
    while (!tempHeap.empty()) {
        const Medicine& med = tempHeap.top();
        file << med.getName() << "," << med.getBatchNo() << ","
             << med.getExpiryDate() << "," << med.getQuantity() << "\n";
        tempHeap.pop();
    }
    file.close();
}

bool Inventory::addMedicine(const Medicine& medicine) {
    if (!Medicine::isValidDate(medicine.getExpiryDate())) {
        std::cout << "Error: Invalid expiry date format. Use YYYY-MM-DD\n";
        return false;
    }

    if (medicineMap.find(medicine.getBatchNo()) != medicineMap.end()) {
        std::cout << "Error: Medicine with this batch number already exists.\n";
        return false;
    }

    medicineMap[medicine.getBatchNo()] = medicine;
    medicineHeap.push(medicine);
    
    if (isLowStock(medicine.getQuantity())) {
        std::cout << "\033[33mWarning: Low stock for " << medicine.getName() << "\033[0m\n";
    }
    return true;
}

void Inventory::viewEarliestExpiry() const {
    if (medicineHeap.empty()) {
        std::cout << "No medicines in inventory.\n";
        return;
    }

    const Medicine& med = medicineHeap.top();
    std::cout << "\nEarliest expiring medicine:\n"
              << "Name: " << med.getName() << "\n"
              << "Batch No: " << med.getBatchNo() << "\n"
              << "Expiry Date: " << med.getExpiryDate() << "\n"
              << "Quantity: " << med.getQuantity() << "\n";
}

void Inventory::removeExpiredMedicines() {
    std::vector<Medicine> temp;
    int count = 0;

    while (!medicineHeap.empty() && Medicine::isExpired(medicineHeap.top().getExpiryDate())) {
        const Medicine& expired = medicineHeap.top();
        medicineMap.erase(expired.getBatchNo());
        medicineHeap.pop();
        count++;
    }

    if (count > 0) {
        std::cout << "\033[31mRemoved " << count << " expired medicine(s)\033[0m\n";
    } else {
        std::cout << "No expired medicines found.\n";
    }
}

bool Inventory::searchMedicine(const std::string& key) const {
    bool found = false;

    // Search by batch number
    if (medicineMap.find(key) != medicineMap.end()) {
        const Medicine& med = medicineMap.at(key);
        std::cout << "\nMedicine found by batch number:\n"
                  << "Name: " << med.getName() << "\n"
                  << "Batch No: " << med.getBatchNo() << "\n"
                  << "Expiry Date: " << med.getExpiryDate() << "\n"
                  << "Quantity: " << med.getQuantity() << "\n";
        found = true;
    }

    // Search by name
    for (const auto& pair : medicineMap) {
        if (pair.second.getName() == key) {
            const Medicine& med = pair.second;
            if (!found) std::cout << "\nMedicine(s) found by name:\n";
            std::cout << "\nBatch No: " << med.getBatchNo() << "\n"
                      << "Expiry Date: " << med.getExpiryDate() << "\n"
                      << "Quantity: " << med.getQuantity() << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Medicine not found.\n";
    }
    return found;
}

bool Inventory::updateStock(const std::string& batchNo, int newQuantity) {
    if (medicineMap.find(batchNo) == medicineMap.end()) {
        std::cout << "Medicine with this batch number not found.\n";
        return false;
    }

    if (newQuantity < 0) {
        std::cout << "Quantity cannot be negative.\n";
        return false;
    }

    Medicine updatedMed = medicineMap[batchNo];
    updatedMed.setQuantity(newQuantity);
    
    // Remove old entry and add updated one
    std::priority_queue<Medicine, std::vector<Medicine>, std::greater<Medicine>> newHeap;
    while (!medicineHeap.empty()) {
        Medicine med = medicineHeap.top();
        medicineHeap.pop();
        if (med.getBatchNo() != batchNo) {
            newHeap.push(med);
        }
    }
    newHeap.push(updatedMed);
    medicineHeap = newHeap;
    medicineMap[batchNo] = updatedMed;

    if (isLowStock(newQuantity)) {
        std::cout << "\033[33mWarning: Low stock alert!\033[0m\n";
    }
    return true;
}

void Inventory::displayAll() const {
    if (medicineHeap.empty()) {
        std::cout << "No medicines in inventory.\n";
        return;
    }

    auto tempHeap = medicineHeap;
    std::cout << "\nAll Medicines (Sorted by Expiry Date):\n";
    std::cout << std::setw(20) << "Name" << std::setw(15) << "Batch No" 
              << std::setw(15) << "Expiry Date" << std::setw(10) << "Quantity\n";
    std::cout << std::string(60, '-') << "\n";

    while (!tempHeap.empty()) {
        const Medicine& med = tempHeap.top();
        std::cout << std::setw(20) << med.getName() 
                  << std::setw(15) << med.getBatchNo()
                  << std::setw(15) << med.getExpiryDate()
                  << std::setw(10) << med.getQuantity() << "\n";
        tempHeap.pop();
    }
}

void Inventory::saveAndExit() {
    saveToFile();
    std::cout << "Inventory saved successfully.\n";
}

bool Inventory::isLowStock(int quantity) const {
    const int LOW_STOCK_THRESHOLD = 10;
    return quantity < LOW_STOCK_THRESHOLD;
}