#include "Account.h"
#include <string>

Account::Account() {
    for (int i = 0; i < usernameMaxSize; i++) {
        username[i] = ' ';
    }

    for (int i = 0; i < passwordMaxSize; i++) {
        password[i] = ' ';
    }
}

Account::Account(const std::string& _username, const std::string& _password) {
    for (int i = 0; i < usernameMaxSize; i++) {
        if (i < _username.size()) {
            username[i] = _username[i];
        }
        else {
            username[i] = ' ';
        }
    }

    for (int i = 0; i < passwordMaxSize; i++) {
        if (i < _password.size()) {
            password[i] = _password[i];
        }
        else {
            password[i] = ' ';
        }
    }
}

std::string Account::getUsername() const {
    std::string result("");
    int i = 0;
    while (i < usernameMaxSize && username[i] != ' ') {
        result += username[i];
    }
    return result;
}

std::string Account::getFormatedDetails() const {
    return std::string();
}

bool Account::isCorrectPassword(std::string _password) {
    if (_password.size() != passwordMaxSize) {
        return false;
    }

    for (int i = 0; i < passwordMaxSize; i++) {
        if (password[i] != _password[i]) {
            return false;
        }
    }

    return true;
}
