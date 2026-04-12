#pragma once
#include <string>

class Account {
protected:
    static const int usernameMaxSize = 20;
    static const int passwordMaxSize = 8;
    char username[usernameMaxSize];
    char password[passwordMaxSize];
public:
    Account();

    Account(const std::string& _username, const std::string& _password);

    // Get the account details in a decorated way
    std::string getFormatedDetails() const;

    // Get the username of the account
    std::string getUsername() const;

    // Check if the given password is equal to the real password
    bool isCorrectPassword(std::string _password);
  
    bool operator==(const Account& other);
    bool operator>(const Account& other);
    bool operator>=(const Account& other);
    bool operator<(const Account& other);
    bool operator<=(const Account& other);
};