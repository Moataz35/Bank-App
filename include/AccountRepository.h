#pragma once

#include "FileEditor.h"
#include "StringerThings.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <concepts>
#include <type_traits>
namespace fs = std::filesystem;


template<typename T>
concept AllowedTypes = std::is_same_v<T, Account> || std::is_same_v<T, CustomerAccount>;

/*
    @brief AccountRepository is a class used to store objects from the Account class or any class that inherited from the Account class.
*/
template<AllowedTypes AnyAccount>
class AccountRepository {
private:
    fs::path filePath;
    std::map<std::string, AnyAccount> fileData;
public:
    AccountRepository();
    ~AccountRepository();
    void addAccount(const AnyAccount &account);
    void deleteAccount(const AnyAccount &account);
    void replaceAccount(const AnyAccount &oldAccount, const AnyAccount &newAccount);
    bool isFound(const AnyAccount &account);
    AnyAccount getAccount(const std::string& username);
private:
    void getDataFromAccountRepository();
    void refreshAccountRepository();
};

template<AllowedTypes AnyAccount>
AccountRepository<AnyAccount>::AccountRepository() {
    fs::path AccountRepositoryDirectory("AccountRepository");

    if (!fs::exists(AccountRepositoryDirectory)) {
        fs::create_directory(AccountRepositoryDirectory);
    }
    
    filePath = AccountRepositoryDirectory / "data.txt";

    if (!fs::exists(filePath)) {
        myfile::createFile(filePath);
    }

    //std::cout << filePath << std::endl;

    getDataFromAccountRepository();
}


template<AllowedTypes AnyAccount>
AccountRepository<AnyAccount>::~AccountRepository() {
    refreshAccountRepository();
}

// O(log(n))
template<AllowedTypes AnyAccount>
void AccountRepository<AnyAccount>::addAccount(const AnyAccount &account) {
    fileData.insert({account.getUsername(), account});
}


// O(n)
template<AllowedTypes AnyAccount>
void AccountRepository<AnyAccount>::deleteAccount(const AnyAccount &account) {
    fileData.erase(account.getUsername());
}

// O(log(n))
template<AllowedTypes AnyAccount>
void AccountRepository<AnyAccount>::replaceAccount(const AnyAccount &oldAccount, const AnyAccount &newAccount) {
    fileData.erase(oldAccount.getUsername());
    fileData.insert({newAccount.getUsername(), newAccount});
}


template<AllowedTypes AnyAccount>
bool AccountRepository<AnyAccount>::isFound(const AnyAccount &account) {
    std::string username = account.getUsername();
    bool found = fileData.find(username);
    return found;
}

template<AllowedTypes AnyAccount>
AnyAccount AccountRepository<AnyAccount>::getAccount(const std::string &username) {
    
    if (fileData.find(username) != fileData.end()) {
        return fileData[username];
    }

    throw std::runtime_error("AccountRepository::getAccount(): The username was not found.");
}

template<AllowedTypes AnyAccount>
void AccountRepository<AnyAccount>::getDataFromAccountRepository() {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cout << "AccountRepository::getDataFromAccountRepository(): Failed to open the file";
        return;
    }

    AnyAccount temp;
    while ((file >> temp)) {
        fileData.insert({temp.getUsername(), temp});
    }

    file.close();
}


template<AllowedTypes AnyAccount>
void AccountRepository<AnyAccount>::refreshAccountRepository() {
    std::ofstream file(filePath);

    if (!file.is_open()) {
        std::cout << "AccountRepository::refreshAccountRepository(): Failed to open the file";
        return;
    }

    for (auto &element : fileData) {
        file << element.second << std::endl;
    }

    file.close();
}
