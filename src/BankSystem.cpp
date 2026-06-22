//#define MYDEBUG 35
#include "BankSystem.h"
#include "CustomerAccount.h"
#include "FileEditor.h"
#include <conio.h>
#include <filesystem>
#include <string>
#include <iostream>
namespace fs = std::filesystem;

BankSystem::BankSystem() {}

CustomerAccount BankSystem::getCustomerAccount(const std::string& username) {

#ifdef MYDEBUG
        std::cout << std::format("The user entered was: {}\n", username);
#endif


    CustomerAccount account;
    try {
        account = customerAccounts.getAccount(username);
    } 
    catch (std::runtime_error& e) {
        std::cout << e.what() << std::endl;
        throw e;
    }

    return account;
}

void BankSystem::AddCustomerAccount(const CustomerAccount &account) {
    customerAccounts.addAccount(account);
}

void BankSystem::deleteCustomerAccount(const CustomerAccount &account) {
    customerAccounts.deleteAccount(account);
}

void BankSystem::updateAccount(const CustomerAccount &oldAccount, const CustomerAccount &newAccount) {
    customerAccounts.replaceAccount(oldAccount, newAccount);
}

bool BankSystem::isCustomerExist(const std::string &username) {

    CustomerAccount account;
    try {
        account = customerAccounts.getAccount(username);
    }
    catch (std::runtime_error& e) {
#ifdef MYDEBUG
        std::cout << e.what() << std::endl;
#endif
        return false;
    }

    return true;
}
