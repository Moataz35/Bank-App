#include "BankApp.h"
#include "BankSystem.h"
#include "BankAppUI.h"
#include "CustomerAccount.h"
#include <iostream>

BankApp::BankApp() {
    initializeUI();
    logged = false;
}

BankApp::~BankApp() {
    
}

void BankApp::run() {
    userInterface.show();
}

bool BankApp::login(conststr username, conststr password) {
    
    CustomerAccount account;
    try {
        account = system.getCustomerAccount(username);
    }
    catch (std::runtime_error& e) {
        std::cout << e.what() << std::endl;
        userInterface.showMessage("User doesn't exist!");
        return false;
    }

    if (!account.isCorrectPassword(password)) {
        userInterface.showMessage("Incorrect password!");
        return false;
    }
    userAccount = account;
    logged = true;

    return true;
}

bool BankApp::signUp(conststr username, conststr password) {

    const int usernameMaxSize = Account::getUsernameMaxSize();
    const int passwordLength = Account::getPasswordLength();

    if (username.size() > usernameMaxSize) {
        conststr message = std::format("Your username exceeded the max allowed size of {}", usernameMaxSize);
        userInterface.showMessage(message);
        return false;
    }

    if (system.isCustomerExist(username)) {
        userInterface.showMessage("This username already exists. Choose another one.");
        return false;
    }

    if (password.size() != passwordLength) {
        conststr message = std::format("Password must be {} characters length", passwordLength);
        userInterface.showMessage(message);
        return false;
    }

    userAccount = CustomerAccount(username, password);
    system.AddCustomerAccount(userAccount);
    logged = true;
    return true;
}

void BankApp::deposit(float amount) {

    if (amount > 0) {
        CustomerAccount oldAccount = userAccount;
        userAccount.deposit(amount);
        system.updateAccount(oldAccount, userAccount);
    }
}

bool BankApp::withdraw(float amount) {

    float userBalance = userAccount.getBalance();

    if (amount > userBalance) {
        std::string message = std::format("There is no enough money in this account. The current balance {}", userBalance);
        userInterface.showMessage(message);
        return false;
    }

    CustomerAccount oldAccount = userAccount;
    userAccount.withdraw(amount);
    system.updateAccount(oldAccount, userAccount);
    
    return true;
}

std::string BankApp::getAccountDetails() {

    std::string details = userAccount.getFormatedDetails();
    return details;
}

void BankApp::logOut() {
    
    logged = false;
}

void BankApp::deleteAccount() {
    
    system.deleteCustomerAccount(userAccount);
    logged = false;
}

void BankApp::initializeUI() {

    const int usernameMaxSize = Account::getUsernameMaxSize();
    const int passwordLength = Account::getPasswordLength();
    
    userInterface.setUsernameMaxSize(usernameMaxSize);
    userInterface.setPasswordLength(passwordLength);

    userInterface.setValidateLoginCallback(
        [&](conststr username, conststr password) {
            return this->login(username, password);
        }
    );

    userInterface.setValidateSignUpCallback(
        [&](conststr username, conststr password) {
            return this->signUp(username, password);
        }
    );

    userInterface.setDepositCallback(
        [&](float amount) {
            this->deposit(amount);
        }
    );

    userInterface.setWithdrawCallback(
        [&](float amount) {
            return this->withdraw(amount);
        }
    );
    
    userInterface.setAccountDetailsCallback(
        [&]() {
            return this->getAccountDetails();
        }
    );

    userInterface.setLogOutCallback(
        [&]() {
            this->logOut();
        }
    );

    userInterface.setDeleteAccountCallback(
        [&]() {
            this->deleteAccount();
        }
    );
}
