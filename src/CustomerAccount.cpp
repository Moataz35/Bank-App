#include "CustomerAccount.h"
#include <format>
#include <string>

CustomerAccount::CustomerAccount() : balance(0) {}

CustomerAccount::CustomerAccount(const std::string& _username, const std::string& _password) : Account(_username, _password) {}

std::string CustomerAccount::getFormatedDetails() const {

    std::string _username = getUsername();
    std::string formated = 
        std::format("{:<20}{:<20}\n", "Username", "Balance")
        +
        std::format("{:-<40}\n", "")
        +
        std::format("{:<20}{:<20}\n", _username, balance)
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

bool CustomerAccount::operator==(const CustomerAccount& other) {

    return Account::operator==(other);
}

bool CustomerAccount::operator>(const CustomerAccount &other) {
    
    return Account::operator>(other);
}

bool CustomerAccount::operator>=(const CustomerAccount &other) {
    
    return Account::operator>=(other);
}

bool CustomerAccount::operator<(const CustomerAccount &other) {
    
    return Account::operator<(other);
}

bool CustomerAccount::operator<=(const CustomerAccount &other) {
    
    return Account::operator<=(other);
}
