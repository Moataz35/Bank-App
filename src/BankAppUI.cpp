#include "BankAppUI.h"
#include "Console.h"
#include "StringerThings.h"
#include <iostream>
#include <format>
#include <vector>
#include <limits>


void BankAppUI::show() {
    
    showAppHeader();

    showMainScreen();
}

void BankAppUI::setUsernameMaxSize(const int usernameMaxSize) {
    this->usernameMaxSize = usernameMaxSize;
}

void BankAppUI::setPasswordLength(const int passwordLength) {
    this->passwordLength = passwordLength;
}

void BankAppUI::setValidateLoginCallback(std::function<bool(conststr, conststr)> isSuccessLoginFunction) {
    this->isSuccessLogin = isSuccessLoginFunction;
}

void BankAppUI::setValidateSignUpCallback(std::function<bool(conststr, conststr)> isSuccessSignUpFunction) {
    this->isSuccessSignUp = isSuccessSignUpFunction;
}

void BankAppUI::setDepositCallback(std::function<void(const float)> depositFunction) {
    this->deposit = depositFunction;
}

void BankAppUI::setWithdrawCallback(std::function<bool(const float)> withdrawFunction) {
    this->withdraw = withdrawFunction;
}

void BankAppUI::setAccountDetailsCallback(std::function<std::string()> getAccountDetailsFunction) {
    this->getAccountDetails = getAccountDetailsFunction;
}

void BankAppUI::setLogOutCallback(std::function<void()> logOutFunction) {
    this->logOut = logOutFunction;
}

void BankAppUI::setDeleteAccountCallback(std::function<void()> deleteAccountFunction) {
    this->deleteAccount = deleteAccountFunction;
}

void BankAppUI::showMessage(conststr message) {
    std::cout << std::endl;
    std::cout << message;
    std::cout << std::endl;
}

int BankAppUI::getUserChoice(const int choicesBegin, const int choicesEnd) {

    std::cout << "Your choice number: ";
    std::string choiceInput = Console::ReadLine();
    
    int choice = -1;
    
    bool isValidCast = stringer::TryCastToInt(choiceInput, &choice);
    

    while (!isValidCast || choice < choicesBegin || choice > choicesEnd) {

        if (!isValidCast) {
            std::cout << "You need to type the number of the choice\n";
        }
        else {
            std::cout << "Invalid choice number!\n";
        }
        
        std::cout << "Choose again: ";
        choiceInput = Console::ReadLine();
        isValidCast = stringer::TryCastToInt(choiceInput, &choice);
    }


    return choice;
}

float BankAppUI::getUserPositiveFloat() {

    std::cout << "Enter a positive number: ";
    std::string userInput = Console::ReadLine();

    float number = -1.0f;

    bool isValidCast = stringer::TryCastToFloat(userInput, &number);

    while (!isValidCast || number < 0) {

        if (!isValidCast) {
            std::cout << "You need to type a positive number\n";
        }
        else {
            std::cout << "I said you must type a (positive) number\n";
        }

        std::cout << "Enter a positive number: ";
        userInput = Console::ReadLine();
        isValidCast = stringer::TryCastToFloat(userInput, &number);
    }

    return number;
}

void BankAppUI::showAppHeader()
{

    std::string appHeader = 
        std::format("{:#^40}\n", "")
        +
        std::format("{:#^40}\n", " The International Bank ")
        +
        std::format("{:#^40}\n", "")
        +
        std::format("{:^40}", "Welcome to our application")
    ;

    std::cout << appHeader << std::endl;
}

void BankAppUI::showMainScreen() {
    std::cout << std::endl;

    std::vector<std::string> choices = {
        "Exit",
        "Login",
        "Sign Up"
    };

    for (int i = 0; i < choices.size(); i++) {
        std::cout << std::format("{}. {}", i, choices[i]) << std::endl;
    
    }

    const int firstChoice = 0;
    const int lastChoice = choices.size() - 1;
    
    const int userChoice = getUserChoice(firstChoice, lastChoice);

    if (choices[userChoice] == "Exit") {
        return;
    }
    else if (choices[userChoice] == "Login") {
        showLoginScreen();
    }
    else if (choices[userChoice] == "Sign Up") {
        showSignUpScreen();
    }

    showOperationsScreen();
}

void BankAppUI::showSignUpScreen() {

    std::cout << std::endl;

    std::cout << "Please enter your username and password\n";
    std::cout << std::format("Maximum username length is {} characters\n", usernameMaxSize);
    std::cout << std::format("The password must contain {} characters exactly\n", passwordLength);

    std::string username, password;
    std::cout << "Username: ";
    username = Console::ReadLine();

    std::cout << "Password: ";
    password = Console::ReadLine();
    
    while (!isSuccessSignUp(username, password)) {

        std::cout << "Username: ";
        username = Console::ReadLine();

        std::cout << "Password: ";
        password = Console::ReadLine();
    }

    std::cout << std::format("{:-<20}\n", "");
    std::cout << "Successful sign-up operation\n";
    std::cout << std::format("{:-<20}\n", "");

    std::cout << std::endl;
}

void BankAppUI::showLoginScreen() {

    std::cout << std::endl;

    std::cout << "Please enter your username and password\n";

    std::string username, password;
    std::cout << "Username: ";
    username = Console::ReadLine();

    std::cout << "Password: ";
    password = Console::ReadLine();
    
    while (!isSuccessLogin(username, password)) {
        
        std::cout << "Username: ";
        username = Console::ReadLine();

        std::cout << "Password: ";
        password = Console::ReadLine();

    }

    std::cout << std::format("{:-<20}\n", "");
    std::cout << "Successful login operation\n";
    std::cout << std::format("{:-<20}\n", "");
    std::cout << std::endl;
}

void BankAppUI::showOperationsScreen() {

    operations:

    std::cout << std::endl;

    std::vector<std::string> choices = {
        "Deposit money",
        "Withdraw money",
        "Show account details",
        "Log out",
        "Delete Account"
    };

    for (int i = 0; i < choices.size(); i++) {
        std::cout << std::format("{}. {}", i, choices[i]) << std::endl;
    
    }

    const int firstChoice = 0;
    const int lastChoice = choices.size() - 1;

    const int userChoice = getUserChoice(firstChoice, lastChoice);


    if (choices[userChoice] == "Deposit money") {

        float amount = getUserPositiveFloat();
        deposit(amount);
        goto operations;

    }
    else if (choices[userChoice] == "Withdraw money") {

        float amount = getUserPositiveFloat();
        while (!withdraw(amount)) {
            amount = getUserPositiveFloat();
        }
        goto operations;

    }
    else if (choices[userChoice] == "Show account details") {

        const std::string details = getAccountDetails();
        std::cout << details << std::endl;
        goto operations;

    }
    else if (choices[userChoice] == "Log out") {
        logOut();
        showMainScreen();
    }
    else if (choices[userChoice] == "Delete Account") {
        deleteAccount();
        showMainScreen();
    }

    std::cout << std::endl;
}
