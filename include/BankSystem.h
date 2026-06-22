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
    // Get a specific customer account from the AccountRepository
    CustomerAccount getCustomerAccount(const std::string& username);
    void AddCustomerAccount(const CustomerAccount& account);
    void deleteCustomerAccount(const CustomerAccount& account);
    void updateAccount(const CustomerAccount& oldAccount, const CustomerAccount& newAccount);
    bool isCustomerExist(const std::string& username);
};
