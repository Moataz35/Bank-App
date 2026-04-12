#include "BankSystem.h"
#include "CustomerAccount.h"
#include "FileEditor.h"
#include <conio.h>
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

BankSystem::BankSystem() {
    checkDatabase();
}

CustomerAccount BankSystem::getCustomerAccount(const std::string& username) {

    int fileSize = fs::file_size(customerAccountsFile);
    int l = 0, r = fileSize - 1, mid = (r + l) / 2;

    while (l <= r) {
        if (_kbhit()) {
            char c = _getch();
            if (c == '0') {
                break;
            }
        }

        mid = (r + l) / 2;

        CustomerAccount account;
        myfile::readAtPosition(customerAccountsFile, mid, (char*)&account, sizeof(CustomerAccount));
        std::string currentUsername = account.getUsername();

        if (currentUsername == username) {
            return account;
        }

        if (currentUsername < username) {
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }

    throw std::runtime_error("getCustomerAccount(): Customer was not found!");
}

void BankSystem::createCustomerAccount(const std::string& username, const std::string& password) {
    
    CustomerAccount newAccount(username, password);
    insertInDatabase(newAccount);
}

void BankSystem::deleteCustomerAccount(const std::string& username) {
    CustomerAccount account = getCustomerAccount(username);
    deleteFromDatabase(account);
}

bool BankSystem::isCustomerExist(const std::string &username) {
    CustomerAccount account = getCustomerAccount(username);
    int index = getIndexInDatabase(account);
    return index != -1;
}

float BankSystem::getCustomerBalance(const std::string &username) {
    CustomerAccount account = getCustomerAccount(username);
    float balance = account.getBalance();
    return balance;
}

void BankSystem::depositMoney(const std::string &username, float amount) {

    CustomerAccount account = getCustomerAccount(username);
    account.deposit(amount);

    int index = getIndexInDatabase(account);
    myfile::replaceAtPosition(customerAccountsFile, index, (char*)&account, sizeof(CustomerAccount));
}

void BankSystem::withdrawMoney(const std::string &username, float amount) {

    CustomerAccount account = getCustomerAccount(username);
    account.withdraw(amount);

    int index = getIndexInDatabase(account);
    myfile::replaceAtPosition(customerAccountsFile, index, (char*)&account, sizeof(CustomerAccount));
}

void BankSystem::checkDatabase() {
    fs::path databaseDirectory("database");

    if (!fs::exists(databaseDirectory)) {
        fs::create_directory(databaseDirectory);
    }

    customerAccountsFile = "database/customerAccounts.txt";

    if (!fs::exists(customerAccountsFile)) {
        myfile::createFile(customerAccountsFile);
    }
}

int BankSystem::getInsertionIndex(fs::path filePath, CustomerAccount toInsert) {
    // This function will perform a Binary Search to get the index of the upper bound of toInsert
    // upper bound of x: smallest element that is > x

    int targetPosition = -1;
    int fileSize = fs::file_size(filePath);
    int l = 0, r = fileSize - 1, mid = (r + l) / 2;
    while (l <= r) {
        // If this loop turns to an infinite loop just press 0 to exit it
        if (_kbhit()) {
            char c = _getch();
            if (c == '0') break;
        }

        mid = (r + l) / 2;
        
        CustomerAccount toRead;
        myfile::readAtPosition(filePath, mid, (char*)&toRead, sizeof(CustomerAccount));

        if (toRead > toInsert) {
            targetPosition = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }
    // If there is no upper bound => all the elements in the file are less than or equal the data to insert
    return (targetPosition == -1 ? fileSize : targetPosition);
}

void BankSystem::insertInDatabase(CustomerAccount account) {
    int index = getInsertionIndex(customerAccountsFile, account);
    myfile::insertAtPosition(customerAccountsFile, index, (char*)&account, sizeof(CustomerAccount));
}

int BankSystem::getIndexInDatabase(CustomerAccount account) {

    int fileSize = fs::file_size(customerAccountsFile);
    int l = 0, r = fileSize - 1, mid = (r + l) / 2;
    
    while (l <= r) {
        // If this loop turns to an infinite loop just press 0 to exit it
        if (_kbhit()) {
            char c = _getch();
            if (c == '0') break;
        }

        mid = (r + l) / 2;
        
        CustomerAccount toRead;
        myfile::readAtPosition(customerAccountsFile, mid, (char*)&toRead, sizeof(CustomerAccount));

        if (toRead == account) {
            return mid;
        }

        if (toRead > account) {
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }
    
    return -1;
}

void BankSystem::deleteFromDatabase(CustomerAccount account) {
    int index = getIndexInDatabase(account);
    if (index != -1) {
        myfile::deleteAtPosition(customerAccountsFile, index, sizeof(CustomerAccount));
    }
}
