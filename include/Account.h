#pragma once
#include <string>

class Account {
protected:
    static const int usernameMaxSize = 20;
    static const int passwordLength = 8;
    std::string username;
    std::string password;
public:
    Account();

    Account(const std::string& _username, const std::string& _password);

    // Get the account details in a decorated way
    std::string getFormatedDetails() const;

    // Get the username of the account
    std::string getUsername() const;

    static int getUsernameMaxSize();

    static int getPasswordLength();

    // Check if the given password is equal to the real password
    bool isCorrectPassword(const std::string& _password);
  
    bool operator==(const Account& other);

    bool operator<(const Account& other);

    bool operator<=(const Account& other);

    friend std::ostream& operator<<(std::ostream& os, const Account& account);
    
    friend std::istream& operator>>(std::istream& is, Account& account);
};