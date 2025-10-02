#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>

class Medicine {
private:
    std::string name;
    std::string batchNo;
    std::string expiryDate;  // Format: YYYY-MM-DD
    int quantity;

public:
    Medicine();
    Medicine(const std::string& name, const std::string& batchNo, 
            const std::string& expiryDate, int quantity);

    // Getters
    std::string getName() const;
    std::string getBatchNo() const;
    std::string getExpiryDate() const;
    int getQuantity() const;

    // Setters
    void setQuantity(int newQuantity);

    // Operator overloading for min-heap comparison
    bool operator>(const Medicine& other) const;

    // Helper function to convert date string to comparable format
    static bool isExpired(const std::string& expiryDate);
    static bool isValidDate(const std::string& date);
};

#endif // MEDICINE_H