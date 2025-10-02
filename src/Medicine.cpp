#include "Medicine.h"
#include <sstream>
#include <chrono>
#include <ctime>
#include <iomanip>

Medicine::Medicine() : quantity(0) {}

Medicine::Medicine(const std::string& name, const std::string& batchNo,
                 const std::string& expiryDate, int quantity)
    : name(name), batchNo(batchNo), expiryDate(expiryDate), quantity(quantity) {}

std::string Medicine::getName() const { return name; }
std::string Medicine::getBatchNo() const { return batchNo; }
std::string Medicine::getExpiryDate() const { return expiryDate; }
int Medicine::getQuantity() const { return quantity; }

void Medicine::setQuantity(int newQuantity) { quantity = newQuantity; }

bool Medicine::operator>(const Medicine& other) const {
    return expiryDate > other.expiryDate;
}

bool Medicine::isExpired(const std::string& expiryDate) {
    if (!isValidDate(expiryDate)) return false;

    std::tm tm = {};
    std::stringstream ss(expiryDate);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    
    auto now = std::chrono::system_clock::now();
    auto today = std::chrono::system_clock::to_time_t(now);
    
    return std::mktime(&tm) < today;
}

bool Medicine::isValidDate(const std::string& date) {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;
    
    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit(date[i])) return false;
    }
    
    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));
    
    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    
    return true;
}