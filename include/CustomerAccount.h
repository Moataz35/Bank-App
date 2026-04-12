#pragma once
#include "Account.h"
#include <string>

class CustomerAccount : Account {
private:
    float balance;
public:
    CustomerAccount();

    CustomerAccount(const std::string& _username, const std::string& _password);

    // Get the account details in a decorated way
    std::string getFormatedDetails() const;

    // Get the balance of the current customer
    float getBalance();

    // Add amount of money to customer balance
    void deposit(float amount);

    // Take amount of money from the customer balance
    void withdraw(float amount);

    bool operator==(const CustomerAccount& other);
    bool operator>(const CustomerAccount& other);
    bool operator>=(const CustomerAccount& other);
    bool operator<(const CustomerAccount& other);
    bool operator<=(const CustomerAccount& other);
};