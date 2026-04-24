#include "BankSystem.h"
#include "BankAppUI.h"
#include "CustomerAccount.h"
#include <string>
using conststr = const std::string&;

class BankApp {
private:
    BankSystem system;
    BankAppUI userInterface;
    CustomerAccount userAccount;
    bool logged;
public:
    BankApp();

    ~BankApp();

    void run();

    bool login(conststr username, conststr password);

    bool signUp(conststr username, conststr password);

    void deposit(float amount);

    bool withdraw(float amount);

    std::string getAccountDetails();

    void logOut();

    void deleteAccount();

private:
    void initializeUI();
};