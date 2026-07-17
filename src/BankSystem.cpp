//#define MYDEBUG 35
#include "BankSystem.h"
#include "CustomerAccount.h"
#include "FileEditor.h"
#include <filesystem>
#include <string>
#include <iostream>
namespace fs = std::filesystem;

BankSystem::BankSystem() {}

bool BankSystem::isCustomerExist(const std::string &username) {
    bool found = customerAccounts.isFound(username);
    return found;
}

bool BankSystem::createCustomerAccount(const std::string& username, const std::string& password) {

    const int usernameMaxSize = Account::getUsernameMaxSize();
    if (username.size() > usernameMaxSize) {
        return false;
    }
    
    bool found = customerAccounts.isFound(username);
    if (found) {
        // username already exists
        return false;
    }
    
    const int passwordLength = Account::getPasswordLength();
    if (password.size() != passwordLength) {
        return false;
    }

    CustomerAccount account(username, password);
    customerAccounts.addAccount(account);
    return true;
}

bool BankSystem::deleteCustomerAccount(const std::string& username) {
    bool success = customerAccounts.deleteAccount(username);
    return success;
}

bool BankSystem::loginCustomer(const std::string &username, const std::string &password) {
    if (!isCustomerExist(username)) {
        return false;
    }

    CustomerAccount& account = customerAccounts.getAccount(username);

    bool isThePassword = account.isCorrectPassword(password);
    
    return isThePassword;
}

bool BankSystem::deposit(const std::string &username, float amount) {
    if (amount <= 0) {
        return false;
    }

    if (!isCustomerExist(username)) {
        return false;
    }

    CustomerAccount& account = customerAccounts.getAccount(username);
    account.deposit(amount);
    return true;
}

bool BankSystem::withdraw(const std::string &username, float amount) {
    if (amount <= 0) {
        return false;
    }

    if (!isCustomerExist(username)) {
        return false;
    }

    CustomerAccount& account = customerAccounts.getAccount(username);

    if (amount > account.getBalance()) {
        return false;
    }

    account.withdraw(amount);
    return true;
}

std::string BankSystem::getCustomerInfo(const std::string &username) {
    CustomerAccount& account = customerAccounts.getAccount(username);
    std::string info = account.getFormatedDetails();
    return info;
}
