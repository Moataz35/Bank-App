#include "CustomerAccount.h"
#include <format>
#include <string>
#include <iostream>

CustomerAccount::CustomerAccount() : balance(0) {}

CustomerAccount::CustomerAccount(const std::string& _username, const std::string& _password) 
: Account(_username, _password), balance(0) {}

std::string CustomerAccount::getFormatedDetails() const {

    std::string _username = getUsername();
    std::string formated = 
        std::format("{:-<40}\n", "")
        +
        std::format("{:<20}{:<20}\n", "Username", "Balance")
        +
        std::format("{:-<40}\n", "")
        +
        std::format("{:<20}{:<20}\n", _username, balance)
        +
        std::format("{:-<40}\n", "")
    ;
    return formated;
}

float CustomerAccount::getBalance() {
    return balance;
}

void CustomerAccount::deposit(float amount) {
    if (amount < 0) {
        throw std::runtime_error("CustomerAccount::deposit(): Can't add a negative amount");
    }

    balance += amount;
}

void CustomerAccount::withdraw(float amount) {
    if (amount < 0) {
        throw std::runtime_error("CustomerAccount::deposit(): Can't withdraw a negative amount");
    }

    if (amount > balance) {
        throw std::runtime_error("CustomerAccount::deposit(): There is no enough balance in this account");
    }

    balance -= amount;
}

std::ostream& operator<<(std::ostream& os, const CustomerAccount &account) {
    os << account.username << ' ' << account.password << ' ' << account.balance;
    return os;
}

std::istream& operator>>(std::istream& is, CustomerAccount &account) {
    is >> account.username;
    is >> account.password;
    is >> account.balance;
    return is;
}

