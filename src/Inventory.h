#ifndef INVENTORY_H
#define INVENTORY_H

#include <queue>
#include <vector>
#include <unordered_map>
#include "Medicine.h"

class Inventory {
private:
    std::priority_queue<Medicine, std::vector<Medicine>, std::greater<Medicine>> medicineHeap;
    std::unordered_map<std::string, Medicine> medicineMap;  // Key: batchNo
    const std::string dataFile = "../data/medicines.txt";

    void loadFromFile();
    void saveToFile() const;
    bool isLowStock(int quantity) const;

public:
    Inventory();
    ~Inventory();

    bool addMedicine(const Medicine& medicine);
    void viewEarliestExpiry() const;
    void removeExpiredMedicines();
    bool searchMedicine(const std::string& key) const;  // Search by name or batchNo
    bool updateStock(const std::string& batchNo, int newQuantity);
    void displayAll() const;
    void saveAndExit();
};

#endif // INVENTORY_H