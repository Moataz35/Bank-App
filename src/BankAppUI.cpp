#include "BankAppUI.h"
#include <conio.h>
#include <iostream>
#include <format>
#include <vector>

void BankAppUI::showMessage(conststr message) {
    std::cout << std::endl;
    std::cout << message;
    std::cout << std::endl;
}

void BankAppUI::showAppHeader()
{

    std::string appHeader = 
        std::format("{:#^40}\n", "")
        +
        std::format("{:#^40}\n", "The Awanta Bank")
        +
        std::format("{:#^40}\n", "")
    ;

    std::cout << appHeader << std::endl;
}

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

void BankAppUI::showMainScreen()
{
    std::vector<std::string> choices = {
        "Exit",
        "Login",
        "Sign Up"
    };

    for (int i = 0; i < choices.size(); i++) {
        std::cout << std::format("{}. {}", i, choices[i]) << std::endl;
    }

    std::cout << "Your choice number: ";
    int choice = -1;
    std::cin >> choice;

    while (choice < 0 || choice >= choices.size()) {
        std::cout << "Invalid choice!\n";
        std::cout << "Choose again: ";
        std::cin >> choice;
    }

    if (choices[choice] == "Login") {
        showLoginScreen();
    }
    else if (choices[choice] == "Sign Up") {
        showSignUpScreen();
    }
}

void BankAppUI::showSignUpScreen() {

    std::cout << "Please enter your username and password\n";
    std::cout << std::format("Maximum username length is {} characters\n", usernameMaxSize);
    std::cout << std::format("The password must contain {} characters exactly\n", passwordLength);

    std::string username, password;
    
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    while (!isSuccessSignUp(username, password)) {
        std::cout << "Username: ";
        std::getline(std::cin, username);
        std::cout << "Password: ";
        std::getline(std::cin, password);
    }
}

void BankAppUI::showLoginScreen() {

    std::cout << "Please enter your username and password\n";

    std::string username, password;
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    while (!isSuccessLogin(username, password)) {

        std::cout << "Username: ";
        std::getline(std::cin, username);
        std::cout << "Password: ";
        std::getline(std::cin, password);

    }

    std::cout << std::format("{:-<20}\n", "");
}


