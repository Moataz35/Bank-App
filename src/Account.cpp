#include "Account.h"
#include <string>

Account::Account() {}

Account::Account(const std::string& _username, const std::string& _password) 
: username(_username), password(_password) {}

std::string Account::getUsername() const {
    return username;
}

int Account::getUsernameMaxSize() {
    return usernameMaxSize;
}

int Account::getPasswordLength() {
    return passwordLength;
}

std::string Account::getFormatedDetails() const {
    return std::string();
}

bool Account::isCorrectPassword(const std::string& _password) {
    
    if (_password.size() != password.size()) {
        return false;
    }

    for (int i = 0; i < password.size(); i++) {
        if (password[i] != _password[i]) {
            return false;
        }
    }

    return true;
}


bool Account::operator==(const Account& other) {

    if (username.size() != other.username.size()) {
        return false;
    }

    for (int i = 0; i < username.size(); i++) {
        if (username[i] != other.username[i]) {
            return false;
        }
    }
    // The usernames are equal
    return true;
}

