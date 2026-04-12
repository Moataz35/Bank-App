#pragma once
#include <functional>
#include <string>

class BankAppUI {
private:
    std::function<void(const std::string&, const std::string&)> loginFunction;
    std::function<void(const std::string&, const std::string&)> signUpFunction;

public:
    void show();
    void setOnLoginCallback(std::function<void(const std::string& , const std::string&)> loginFunction);
    void setOnSignUpCallback(std::function<void(const std::string& , const std::string&)> loginFunction);
    void showIvalidCredentialsMessage();
private:
    void showLoginScreen();
};