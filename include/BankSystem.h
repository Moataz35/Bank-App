#pragma once
#include "CustomerAccount.h"
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

class BankSystem {
private:
    fs::path customerAccountsFile;
public:
    BankSystem();
    // Get a specific customer account from the database
    CustomerAccount getCustomerAccount(const std::string& username);
    void createCustomerAccount(const std::string& username, const std::string& password);
    void deleteCustomerAccount(const std::string& username);
    bool isCustomerExist(const std::string& username);
    float getCustomerBalance(const std::string& username);
    void depositMoney(const std::string& username, float amount);
    void withdrawMoney(const std::string& username, float amount);
private:
    void checkDatabase();
    int getInsertionIndex(fs::path filePath, CustomerAccount toInsert);
    void insertInDatabase(CustomerAccount account);
    int getIndexInDatabase(CustomerAccount account);
    void deleteFromDatabase(CustomerAccount account);
};
