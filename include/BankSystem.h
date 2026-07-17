#pragma once
#include "CustomerAccount.h"
#include "AccountRepository.h"
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

class BankSystem {
private:
    AccountRepository<CustomerAccount> customerAccounts;
public:
    BankSystem();
    bool isCustomerExist(const std::string& username);
    bool createCustomerAccount(const std::string& username, const std::string& password);
    bool deleteCustomerAccount(const std::string& username);
    bool loginCustomer(const std::string& username, const std::string& password);
    bool deposit(const std::string& username, float amount);
    bool withdraw(const std::string& username, float amount);
    std::string getCustomerInfo(const std::string& username);
};
