#include "ConsoleUI.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include "FixedDepositAccount.h"
#include "Validation.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>   // exit(), atof()

using namespace std;

ConsoleUI::ConsoleUI(Bank& bank) : bank(bank) {   // [Unit 3: Constructor with initializer list]
    currentUser = NULL;
}

// ------------------------------------------------------------ screens

void ConsoleUI::run() {
    cout << fixed << setprecision(2);   // every amount is shown with 2 decimals
    if (bank.createDefaultAdminIfNeeded()) {
        cout << "\nFirst run: a default admin was created.\n"
             << "  Username: admin   PIN: 1234\n  Please log in and change the PIN.\n";
    }
    while (true) {
        cout << "\n========================================\n"
             << "     ONLINE BANK MANAGEMENT SYSTEM\n"
             << "========================================\n"
             << "1. Login\n0. Exit\n";
        int choice = readInt("Choice: ");
        if (choice == 0) {
            cout << "Goodbye.\n";
            return;
        }
        if (choice == 1) loginScreen();
        else cout << "  Invalid choice.\n";
    }
}

void ConsoleUI::loginScreen() {
    string username = readLine("Username: ");
    string pin = readLine("PIN: ");
    currentUser = bank.login(username, pin);
    if (currentUser == NULL) {
        cout << "  Wrong username or PIN.\n";
        return;
    }
    cout << "\nWelcome, " << username << " (" << currentUser->role() << ")\n";

    if (currentUser->isAdmin()) {   // [Unit 4: Run-time polymorphism] Admin and CustomerUser answer differently
        if (currentUser->checkPin("1234"))
            cout << "  Warning: you are still using the default PIN. Please change it (option 12).\n";
        adminMenu();
    } else {
        customerMenu();
    }
    currentUser = NULL;
    cout << "  Logged out.\n";
}

void ConsoleUI::adminMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n----------- ADMIN MENU -----------\n"
             << " 1. Register new customer\n 2. Open account\n 3. Close account\n"
             << " 4. Deposit\n 5. Withdraw\n 6. Transfer\n 7. Mini statement\n"
             << " 8. List all accounts\n 9. List accounts sorted by balance\n"
             << "10. List customers\n11. Look up a transaction by ID\n12. Change my PIN\n"
             << "13. Post yearly interest\n14. Bank report\n 0. Logout\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1:  registerCustomer(); break;
                case 2:  openAccount(); break;
                case 3:  closeAccount(); break;
                case 4:  deposit(); break;
                case 5:  withdraw(); break;
                case 6:  transfer(); break;
                case 7:  miniStatement(); break;
                case 8:  listAllAccounts(); break;
                case 9:  listAccountsSortedByBalance(); break;
                case 10: listCustomers(); break;
                case 11: lookUpTransaction(); break;
                case 12: changePin(); break;
                case 13: postInterest(); break;
                case 14: showReport(); break;
                case 0:  break;
                default: cout << "  Invalid choice.\n";
            }
        } catch (InsufficientFundsException& e) {   // [Unit 6: Multiple catch blocks] most specific class first...
            cout << "  Declined. You can use at most Rs. " << e.getMaxAllowed() << " from this account.\n";
        } catch (BankException& e) {                // ...then the base class catches the rest
            cout << "  " << e.message() << "\n";
        }
        warnIfSaveFailed();
    }
}

void ConsoleUI::customerMenu() {
    Customer* customer = bank.findCustomer(currentUser->getCustomerId());
    if (customer != NULL) cout << "Hello, " << customer->getName() << "!\n";

    int choice = -1;
    while (choice != 0) {
        cout << "\n---------- CUSTOMER MENU ----------\n"
             << "1. My accounts\n2. Deposit\n3. Withdraw\n4. Transfer\n"
             << "5. Mini statement\n6. Change my PIN\n0. Logout\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: showMyAccounts(); break;
                case 2: deposit(); break;
                case 3: withdraw(); break;
                case 4: transfer(); break;
                case 5: miniStatement(); break;
                case 6: changePin(); break;
                case 0: break;
                default: cout << "  Invalid choice.\n";
            }
        } catch (InsufficientFundsException& e) {
            cout << "  Declined. You can use at most Rs. " << e.getMaxAllowed() << " from this account.\n";
        } catch (BankException& e) {
            cout << "  " << e.message() << "\n";
        }
        warnIfSaveFailed();
    }
}

// ------------------------------------------------------------ admin actions

void ConsoleUI::registerCustomer() {
    string name = readText("Customer name: ");
    string phone = readPhone("Phone (10 digits): ");
    string username = readNewUsername("Choose a username: ");
    string pin = readNewPin("Choose a 4-digit PIN: ");
    int id = bank.addCustomer(name, phone, username, pin);
    cout << "  Customer registered with ID " << id << ". They can log in as '" << username << "'.\n";
}

void ConsoleUI::openAccount() {
    int customerId = readInt("Customer ID: ");
    Customer* customer = bank.findCustomer(customerId);
    if (customer == NULL) {
        cout << "  No customer with ID " << customerId << ".\n";
        return;
    }
    cout << "Account type:\n"
         << "  1. Savings (keep at least Rs. " << SavingsAccount::MIN_BALANCE << ", "
         << SavingsAccount::INTEREST_RATE << "% interest)\n"
         << "  2. Current (overdraft up to Rs. " << CurrentAccount::OVERDRAFT_LIMIT << ", no interest)\n"
         << "  3. Fixed Deposit (" << FixedDepositAccount::INTEREST_RATE << "% interest, locked for "
         << FixedDepositAccount::LOCK_IN_MONTHS << " months, " << FixedDepositAccount::PENALTY_RATE
         << "% penalty if withdrawn early)\n";
    int choice = readInt("Choice: ");
    if (choice < 1 || choice > 3) {
        cout << "  Invalid account type.\n";
        return;
    }
    string types[4] = { "", "Savings", "Current", "FixedDeposit" };
    double minimum[4] = { 0, SavingsAccount::MIN_BALANCE, 0, 0.01 };

    double amount = readAmount("Opening deposit: Rs. ", minimum[choice]);
    int number = bank.openAccount(customerId, types[choice], amount);
    cout << "  " << types[choice] << " account " << number << " opened for " << customer->getName() << ".\n";
}

void ConsoleUI::closeAccount() {
    int number = readInt("Account number to close: ");
    Account* account = bank.findAccount(number);
    if (account == NULL) throw AccountNotFoundException(number);
    double balance = account->getBalance();
    if (balance >= 0 && !readYesNo("Close account " + toText(number) + " and pay out Rs. " +
                                   moneyText(balance) + "? ")) {
        cout << "  Cancelled.\n";
        return;
    }
    bank.closeAccount(number);   // throws if the account is overdrawn
    cout << "  Account " << number << " closed. Pay Rs. " << balance << " to the customer.\n";
}

void ConsoleUI::listAllAccounts() {
    printAccounts(bank.getAccounts());
    cout << "Total open accounts: " << Account::getTotalAccounts() << "\n";   // [Unit 2: Static member function]
}

void ConsoleUI::listAccountsSortedByBalance() {
    cout << "(sorted by balance, lowest first)\n";
    printAccounts(bank.getAccountsSortedByBalance());
}

void ConsoleUI::listCustomers() {
    const vector<Customer>& list = bank.getCustomers();
    if (list.empty()) {
        cout << "  No customers yet.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(32) << "Name" << setw(14) << "Phone" << "Accounts\n";
    for (int i = 0; i < (int)list.size(); i++) {
        cout << setw(6) << list[i].getId() << setw(32) << list[i].getName() << setw(14) << list[i].getPhone();
        vector<int> numbers = list[i].getAccountNumbers();
        for (int j = 0; j < (int)numbers.size(); j++) {
            cout << numbers[j] << " ";
        }
        cout << "\n";
    }
}

void ConsoleUI::lookUpTransaction() {
    int count = bank.getTransactionCount();
    if (count == 0) {
        cout << "  No transactions yet.\n";
        return;
    }
    cout << "Transaction IDs go from 0 to " << count - 1 << ".\n";
    int id = readInt("Transaction ID: ");
    Transaction t;
    if (bank.findTransactionInFile(id, t)) {
        printTransactionHeader();
        cout << t << "\n";
    } else {
        cout << "  No transaction with ID " << id << ".\n";
    }
}

void ConsoleUI::postInterest() {
    if (!readYesNo("Add one year of interest to every account? ")) {
        cout << "  Cancelled.\n";
        return;
    }
    double total;
    int paid = bank.postYearlyInterest(total);
    if (paid == -1) cout << "  Interest has already been posted this year.\n";
    else cout << "  Interest posted to " << paid << " account(s). Total: Rs. " << total << "\n";
}

void ConsoleUI::showReport() {
    vector<TypeSummary> lines = bank.getSummaryByType();
    double total = 0;
    int count = 0;
    cout << "\n----------- BANK REPORT (" << Date::today() << ") -----------\n"
         << "Customers: " << bank.getCustomers().size() << "\n\n"
         << left << setw(16) << "Account type" << right << setw(8) << "Count" << setw(16) << "Total balance" << "\n";
    for (int i = 0; i < (int)lines.size(); i++) {
        cout << left << setw(16) << lines[i].type << right << setw(8) << lines[i].count
             << setw(16) << lines[i].total << "\n";
        total += lines[i].total;
        count += lines[i].count;
    }
    cout << left << setw(16) << "All accounts" << right << setw(8) << count << setw(16) << total << "\n\n"
         << "Overdraft used (owed to the bank): Rs. " << bank.getTotalOverdraft() << "\n"
         << "Transactions today: " << bank.countTransactionsOn(Date::today())
         << " of " << bank.getTransactionCount() << " in total\n";
}

// ---------------------------------------------- actions for every user

void ConsoleUI::showMyAccounts() {
    printAccounts(bank.getAccountsOfCustomer(currentUser->getCustomerId()));
}

void ConsoleUI::deposit() {
    int number = readInt("Account number: ");
    Account* account = findUsableAccount(number);
    bank.deposit(number, readAmount("Amount to deposit: Rs. ", 0.01));
    cout << "  Deposited. New balance: Rs. " << account->getBalance() << "\n";
}

void ConsoleUI::withdraw() {
    int number = readInt("Account number: ");
    Account* account = findUsableAccount(number);
    double amount = readAmount("Amount to withdraw: Rs. ", 0.01);
    double before = account->getBalance();
    bank.withdraw(number, amount);   // withdraw() is virtual: each type has its own rule
    printPenalty(before - amount - account->getBalance());
    cout << "  Withdrawn. New balance: Rs. " << account->getBalance() << "\n";
}

void ConsoleUI::transfer() {
    int fromNumber = readInt("From account: ");
    Account* from = findUsableAccount(fromNumber);
    int toNumber = readInt("To account: ");
    double amount = readAmount("Amount to transfer: Rs. ", 0.01);
    double before = from->getBalance();
    bank.transfer(fromNumber, toNumber, amount);   // Bank checks the rest and throws if wrong
    printPenalty(before - amount - from->getBalance());
    cout << "  Transferred. New balance of " << fromNumber << ": Rs. " << from->getBalance() << "\n";
}

// [Unit 2: Array of objects] Uses an ARRAY OF OBJECTS made with new[] and freed with delete[].
void ConsoleUI::miniStatement() {
    int number = readInt("Account number: ");
    findUsableAccount(number);
    Transaction* last = new Transaction[MINI_STATEMENT_SIZE];
    int count = bank.getLastTransactions(number, last, MINI_STATEMENT_SIZE);
    if (count == 0) {
        cout << "  No transactions yet.\n";
    } else {
        cout << "Last " << count << " transaction(s) of account " << number << " (newest first):\n";
        printTransactionHeader();
        for (int i = 0; i < count; i++) {
            cout << last[i] << "\n";   // [Unit 3: Overloaded operator<<] friend of Transaction
        }
    }
    delete[] last;
}

void ConsoleUI::changePin() {
    string oldPin = readLine("Current PIN: ");
    string newPin = readNewPin("New 4-digit PIN: ");
    if (readLine("Repeat new PIN: ") != newPin) {
        cout << "  The two new PINs do not match.\n";
        return;
    }
    bank.changePin(currentUser, oldPin, newPin);
    cout << "  PIN changed.\n";
}

// ------------------------------------------------------------- helpers

// The account must exist AND belong to the user. A customer gets the same
// "not found" for other people's accounts, so they cannot find which numbers exist.
Account* ConsoleUI::findUsableAccount(int accountNumber) {
    Account* account = bank.findAccount(accountNumber);
    if (account == NULL || !currentUser->canAccessAccount(*account))   // [Unit 4: Virtual function]
        throw AccountNotFoundException(accountNumber);   // [Unit 6: throw]
    return account;
}

void ConsoleUI::printAccounts(const vector<Account*>& list) {
    if (list.empty()) {
        cout << "  No accounts.\n";
        return;
    }
    cout << left << setw(10) << "Account" << setw(14) << "Type" << setw(10) << "Customer"
         << right << setw(14) << "Balance" << setw(9) << "Rate" << "\n";
    for (int i = 0; i < (int)list.size(); i++) {
        cout << *list[i] << "\n";   // [Unit 3: Overloaded operator<<] friend of Account
    }
}

void ConsoleUI::printTransactionHeader() {
    cout << left << setw(6) << "ID" << setw(12) << "Date" << setw(14) << "Type"
         << right << setw(12) << "Amount" << setw(14) << "Balance" << "\n";
}

void ConsoleUI::printPenalty(double penalty) {
    if (penalty > 0.005) cout << "  Early-withdrawal penalty charged: Rs. " << penalty << "\n";
}

// Bank cannot print, so the UI asks after every action whether saving failed.
void ConsoleUI::warnIfSaveFailed() {
    if (bank.takeSaveError()) {
        cout << "  WARNING: the last change could not be saved to disk.\n"
             << "  Check that the data folder exists and is not read-only.\n";
    }
}

// ------------------------------------------------------- input helpers

// Reads one line; spaces at both ends are ignored.
string ConsoleUI::readLine(string prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {   // input ended (Ctrl+Z); every change is already saved
        cout << "\nInput closed. Goodbye.\n";
        exit(0);
    }
    return trim(line);
}

string ConsoleUI::readText(string prompt) {
    while (true) {
        string text = readLine(prompt);
        if (isValidName(text)) return text;
        cout << "  Please type 1 to " << MAX_TEXT_LENGTH << " characters, without commas.\n";
    }
}

string ConsoleUI::readPhone(string prompt) {
    while (true) {
        string phone = readLine(prompt);
        if (isValidPhone(phone)) return phone;
        cout << "  Please enter exactly 10 digits.\n";
    }
}

string ConsoleUI::readNewUsername(string prompt) {
    while (true) {
        string username = readLine(prompt);
        if (!isValidUsername(username))
            cout << "  A username must be 1 to 30 characters, without spaces or commas.\n";
        else if (bank.usernameExists(username))
            cout << "  That username is already taken.\n";
        else
            return username;
    }
}

string ConsoleUI::readNewPin(string prompt) {
    while (true) {
        string pin = readLine(prompt);
        if (User::isValidPin(pin)) return pin;
        cout << "  A PIN must be exactly 4 digits.\n";
    }
}

// Reads a whole line, so "abc" is refused instead of breaking cin.
int ConsoleUI::readInt(string prompt) {
    int value = 0;
    while (!parseWholeNumber(readLine(prompt), value)) {
        cout << "  Please enter a whole number.\n";
    }
    return value;
}

double ConsoleUI::readAmount(string prompt, double minimum) {
    while (true) {
        string line = readLine(prompt);
        string error = amountError(line, minimum);
        if (error == "") return atof(line.c_str());
        cout << "  " << error << "\n";
    }
}

bool ConsoleUI::readYesNo(string prompt) {
    while (true) {
        string answer = readLine(prompt + "(y/n): ");
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        cout << "  Please type y or n.\n";
    }
}
