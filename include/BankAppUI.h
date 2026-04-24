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
    std::function<void(const float)> deposit;
    std::function<bool(const float)> withdraw;
    std::function<std::string()> getAccountDetails;
    std::function<void()> logOut;
    std::function<void()> deleteAccount;
public:
    void show();

    void setUsernameMaxSize(const int usernameMaxSize);

    void setPasswordLength(const int passwordLength);

    void setValidateLoginCallback(std::function<bool(conststr , conststr)> isSuccessLoginFunction);

    void setValidateSignUpCallback(std::function<bool(conststr, conststr)> isSuccessSignUpFunction);

    void setDepositCallback(std::function<void(const float)> depositFunction);

    void setWithdrawCallback(std::function<bool(const float)> withdrawFunction);

    void setAccountDetailsCallback(std::function<std::string()> getAccountDetailsFunction);

    void setLogOutCallback(std::function<void()> logOutFunction);

    void setDeleteAccountCallback(std::function<void()> deleteAccountFunction);

    void showMessage(conststr message);

private:
    int getUserChoice(const int choicesBegin, const int choicesEnd);
    float getUserPositiveFloat();
    void showAppHeader();
    void showMainScreen();
    void showSignUpScreen();
    void showLoginScreen();
    void showOperationsScreen();
};
