#pragma once
#include <functional>
#include <string>
using conststr = const std::string&;


class BankAppUI {
private:
    int usernameMaxSize;
    int passwordLength;
    std::function<bool(conststr , conststr)> isSuccessLogin;
    std::function<bool(conststr , conststr)> isSuccessSignUp;
public:
    void show();

    void setUsernameMaxSize(const int usernameMaxSize);

    void setPasswordLength(const int passwordLength);

    void setValidateLoginCallback(std::function<bool(conststr , conststr)> isSuccessLoginFunction);

    void setValidateSignUpCallback(std::function<bool(conststr, conststr)> isSuccessSignUpFunction);

    void showMessage(conststr message);

private:
    void showAppHeader();
    void showMainScreen();
    void showSignUpScreen();
    void showLoginScreen();
};
