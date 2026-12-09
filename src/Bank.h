#ifndef BANK_H
#define BANK_H

#include <string>
#include <vector>
#include "Account.h"
#include "Customer.h"
#include "Transaction.h"
#include "User.h"
#include "Storage.h"
#include "BankException.h"

// One line of the admin report.
struct TypeSummary {
    std::string type;
    int count;
    double total;
};

// [Unit 1: Abstraction, encapsulation] [Unit 6: Single Responsibility (SOLID)]
// All banking logic. Bank never uses cin or cout: it returns values, or THROWS a
// BankException when something is not allowed. The UI decides what to show.
class Bank {
private:
    std::vector<Account*> accounts;   // [Unit 4: Base-class pointers -> polymorphism] owned by Bank: deleted in ~Bank()
    std::vector<Customer> customers;
    std::vector<Transaction> transactions;
    std::vector<User*> users;         // owned by Bank: deleted in ~Bank()
    Storage* storage;                 // [Unit 6: Dependency Inversion] NULL = do not save anything
    bool saveFailed;

    // [Unit 3: Copy constructor made private] Copying a Bank would make two Banks delete the same objects.
    // Declared private and never defined = copying is not allowed.
    Bank(const Bank& other);
    Bank& operator=(const Bank& other);

    void recordTransaction(int accountNumber, const char* type, double amount,
                           double balanceAfter, int otherAccount);
    void recordPenalty(Account* account, double balanceWithoutPenalty);
    Account* getAccountOrThrow(int accountNumber);
    void checkAmount(double amount);
    void log(std::string message);
    void save();

public:
    Bank(Storage* storage);
    ~Bank();   // [Unit 3: Destructor]
    bool loadData();

    // Customers and logins
    int addCustomer(std::string name, std::string phone, std::string username, std::string pin);
    Customer* findCustomer(int customerId);
    const std::vector<Customer>& getCustomers() const { return customers; }
    bool usernameExists(std::string username) const;
    User* login(std::string username, std::string pin);   // NULL if wrong
    void changePin(User* user, std::string oldPin, std::string newPin);
    bool createDefaultAdminIfNeeded();

    // Accounts
    int openAccount(int customerId, std::string type, double initialDeposit);
    void closeAccount(int accountNumber);
    Account* findAccount(int accountNumber);
    const std::vector<Account*>& getAccounts() const { return accounts; }
    std::vector<Account*> getAccountsOfCustomer(int customerId) const;
    std::vector<Account*> getAccountsSortedByBalance() const;

    // Money (these throw when not allowed) [Unit 6: Exceptions]
    void deposit(int accountNumber, double amount);
    void withdraw(int accountNumber, double amount);
    void transfer(int fromAccount, int toAccount, double amount);

    // Transactions
    int getLastTransactions(int accountNumber, Transaction* result, int maxCount) const;
    bool findTransactionInFile(int id, Transaction& result);
    int getTransactionCount() const { return (int)transactions.size(); }
    int countTransactionsOn(const Date& day) const;

    // Interest and report
    int postYearlyInterest(double& totalPosted);   // accounts paid, or -1 if done this year
    std::vector<TypeSummary> getSummaryByType() const;
    double getTotalOverdraft() const;

    bool takeSaveError();   // true (once) if a save failed since the last call
};

#endif
