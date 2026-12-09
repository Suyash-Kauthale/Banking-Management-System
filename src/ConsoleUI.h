#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <string>
#include <vector>
#include "Bank.h"

// [Unit 6: Single Responsibility (SOLID)] The console interface: the only class that uses cin. It reads input,
// calls Bank and shows the result. Bank's exceptions are caught in the menus.
class ConsoleUI {
private:
    Bank& bank;   // [Unit 2: Reference member]
    User* currentUser;   // owned by Bank, NOT deleted here
    static const int MINI_STATEMENT_SIZE = 5;   // [Unit 2: Static constant member]

    // Input helpers: they keep asking until the input is valid.
    std::string readLine(std::string prompt);
    std::string readText(std::string prompt);
    std::string readPhone(std::string prompt);
    std::string readNewUsername(std::string prompt);
    std::string readNewPin(std::string prompt);
    int readInt(std::string prompt);
    double readAmount(std::string prompt, double minimum);
    bool readYesNo(std::string prompt);

    // Screens
    void loginScreen();
    void adminMenu();
    void customerMenu();

    // Actions (one per menu option)
    void registerCustomer();
    void openAccount();
    void closeAccount();
    void deposit();
    void withdraw();
    void transfer();
    void miniStatement();
    void showMyAccounts();
    void listAllAccounts();
    void listAccountsSortedByBalance();
    void listCustomers();
    void lookUpTransaction();
    void changePin();
    void postInterest();
    void showReport();

    Account* findUsableAccount(int accountNumber);
    void printAccounts(const std::vector<Account*>& list);
    void printTransactionHeader();
    void printPenalty(double penalty);
    void warnIfSaveFailed();

public:
    ConsoleUI(Bank& bank);
    void run();
};

#endif
