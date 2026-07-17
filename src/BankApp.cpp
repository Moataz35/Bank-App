#include "BankApp.h"
#include "BankSystem.h"
#include "BankAppUI.h"
#include "CustomerAccount.h"
#include <iostream>

BankApp::BankApp() {
    initializeUI();
}

void BankApp::run() {
    userInterface.show();
}

bool BankApp::login(conststr username, conststr password) {
    
    if (!system.isCustomerExist(username)) {
        userInterface.showMessage("User doesn't exist!");
        return false;
    }

    bool isLogged = system.loginCustomer(username, password);

    if (!isLogged) {
        userInterface.showMessage("Wrong Password!");
        return false;
    }

    currentUsername = username;
    return true;
}

bool BankApp::signUp(conststr username, conststr password) {
    bool successSignUp = system.createCustomerAccount(username, password);

    if (!successSignUp) {
        return false;
    }

    currentUsername = username;
    return successSignUp;
}

void BankApp::deposit(float amount) {

    system.deposit(currentUsername, amount);  

}

bool BankApp::withdraw(float amount) {

    bool successWidthdraw = system.withdraw(currentUsername, amount);

    if (!successWidthdraw) {
        std::string message = std::format("There is no enough money in this account.");
        userInterface.showMessage(message);
        return false;
    }

    return true;
}

std::string BankApp::getAccountDetails() {

    std::string details = system.getCustomerInfo(currentUsername);
    return details;
}

void BankApp::logOut() {
    
    currentUsername.clear();
}

void BankApp::deleteAccount() {
    
    system.deleteCustomerAccount(currentUsername);
    currentUsername.clear();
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
